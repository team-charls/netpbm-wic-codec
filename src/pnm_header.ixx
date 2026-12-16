// SPDX-FileCopyrightText: © 2020 Team CharLS
// SPDX-License-Identifier: BSD-3-Clause

module;

#include "intellisense.hpp"

export module pnm_header;

import std;
import <win.hpp>;
import winrt_base;

import buffered_stream_reader;
import hresults;
import util;

using std::uint32_t;
using winrt::throw_hresult;

export enum class image_type { black_and_white, grayscale, rgb, rgba};

export struct pnm_header
{
    image_type image_type;
    bool AsciiFormat;
    uint32_t width;
    uint32_t height;
    USHORT MaxColorValue;

    pnm_header() = default;

    explicit pnm_header(buffered_stream_reader& streamReader)
    {
        winrt::check_hresult(parse(streamReader));
    }

    HRESULT parse(buffered_stream_reader& streamReader)
    {
        char magic[2];
        ULONG bytesRead;

        streamReader.read_bytes(&magic, sizeof(magic), &bytesRead);
        if (bytesRead != sizeof(magic))
            return wincodec::error_bad_header;

        if (magic[0] != 'P')
            return wincodec::error_bad_header;

        AsciiFormat = false;

        switch (magic[1])
        {
        case '1': // P1: bitmap, ASCII
            AsciiFormat = true;
            [[fallthrough]];
        case '4': // P4: bitmap, binary
            image_type = image_type::black_and_white;
            break;
        case '2': // P2: graymap, ASCII
            AsciiFormat = true;
            [[fallthrough]];
        case '5': // P5: graymap, binary
            image_type = image_type::grayscale;
            break;
        case '3': // P3: pixmap, ASCII
            AsciiFormat = true;
            [[fallthrough]];
        case '6': // P6: pixmap, binary
            image_type = image_type::rgb;
            break;
        case '7': // P7: PAM (Portable Arbitrary Map)
            return parse_pam_header(streamReader);

        default:
            return wincodec::error_bad_header;
        }

        if (AsciiFormat)
            return wincodec::error_bad_header; // not supported yet.

        width = streamReader.read_int();
        height = streamReader.read_int();

        if (width < 1 || height < 1)
            return wincodec::error_bad_header;

        int maxColorValue;

        if (image_type != image_type::black_and_white)
        {
            maxColorValue = streamReader.read_int();
        }
        else
            maxColorValue = 1;

        if (maxColorValue < 1 || maxColorValue > 65535)
            return wincodec::error_bad_header;

        MaxColorValue = static_cast<USHORT>(maxColorValue);

        return S_OK;
    }

    HRESULT parse_pam_header(buffered_stream_reader& streamReader)
    {
        char token_buffer[9];
        std::string tuple_type;
        std::optional<uint32_t> local_width;
        std::optional<uint32_t> local_height{};
        std::optional<uint32_t> depth{};

        for (;;)
        {
            streamReader.read_string(token_buffer, 9);
            const std::string_view token{token_buffer};
            if (token == "ENDHDR")
                break;

            if (token == "HEIGHT")
            {
                if (local_height.has_value())
                    return wincodec::error_bad_header;

                local_height = streamReader.read_int();
            }
            else if (token == "WIDTH")
            {
                if (local_width.has_value())
                    return wincodec::error_bad_header;

                local_width = streamReader.read_int();
            }
            else if (token == "DEPTH")
            {
                if (depth.has_value())
                    return wincodec::error_bad_header;
                depth = streamReader.read_int();

                switch (*depth)
                {
                case 1:
                    image_type = image_type::grayscale;
                    break;
                case 3:
                    image_type = image_type::rgb;
                    break;
                case 4:
                    image_type = image_type::rgba;
                    break;

                default:
                    return wincodec::error_bad_header;
                }
            }
            else if (token == "MAXVAL")
            {
                MaxColorValue = static_cast<USHORT>(streamReader.read_int());
            }
            else if (token == "TUPLTYPE")
            {
                char tuple_type_buffer[17];
                streamReader.read_string(tuple_type_buffer, 16);
                tuple_type = tuple_type_buffer;
            }
        }

        if (!local_width.has_value() || !local_height.has_value() || !depth.has_value())
            return wincodec::error_bad_header;

        switch (image_type)
        {
        case image_type::grayscale:
            if (tuple_type != "GRAYSCALE")
                return wincodec::error_bad_header;
            break;

        case image_type::rgb:
            if (tuple_type != "RGB")
                return wincodec::error_bad_header;
            break;

        case image_type::rgba:
            if (tuple_type != "RGB_ALPHA")
                return wincodec::error_bad_header;
            break;

        default:
            return wincodec::error_bad_header;
        }

        width = local_width.value();
        height = local_height.value();

        return S_OK;
    }
};


export [[nodiscard]] std::optional<std::pair<GUID, uint32_t>> try_get_pixel_format_and_shift(const image_type image_type,
                                                                                             const uint32_t bits_per_sample)
{
    switch (image_type)
    {
    case image_type::black_and_white:
        break;

    case image_type::grayscale:
        switch (bits_per_sample)
        {
        case 2:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat2bppGray, 0));

        case 4:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat4bppGray, 0));

        case 8:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat8bppGray, 0));

        case 10:
        case 12:
        case 16:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat16bppGray, 16 - bits_per_sample));

        default:
            break;
        }
        break;

    case image_type::rgb:
        switch (bits_per_sample)
        {
        case 8:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat24bppRGB, 0));
        case 16:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat48bppRGB, 0));
        default:
            break;
        }
        break;

    case image_type::rgba:
        switch (bits_per_sample)
        {
        case 8:
            return std::make_optional(std::make_pair(GUID_WICPixelFormat32bppRGBA, 0));
        default:
            break;
        }
        break;
    }

    return std::nullopt;
}


export bool is_pnm_file(_In_ IStream* stream)
{
    try
    {
        buffered_stream_reader stream_reader{stream};

        HRESULT hr = pnm_header().parse(stream_reader);
        if (SUCCEEDED(hr))
            return true;
    }
    catch (winrt::hresult_error const&)
    {
        // Failed I/O operations are considered as not a PNM file.
    }

    return false;
}
