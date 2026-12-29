// SPDX-FileCopyrightText: © 2021 Team CharLS
// SPDX-License-Identifier: BSD-3-Clause

#include "cpp_unit_test.hpp"

import std;
import <win.hpp>;
import winrt_base;

import pnm_header;
import buffered_stream_reader;
import test.util;

using std::array;
using std::byte;
using winrt::com_ptr;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(pnm_header_test)
{
public:
    TEST_METHOD(is_decodable_pnm_file_for_a) // NOLINT
    {
        constexpr array initial_values{byte{'A'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_a1) // NOLINT
    {
        constexpr array initial_values{byte{'A'}, byte{'1'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p1) // NOLINT
    {
        constexpr array initial_values{byte{'P'}, byte{'1'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p2) // NOLINT
    {
        constexpr array initial_values{byte{'P'}, byte{'2'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p3) // NOLINT
    {
        constexpr array initial_values{byte{'P'}, byte{'3'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p4) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'4'}, byte{'\n'}, byte{'4'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'3'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'2'}, byte{'5'},  byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p5) // NOLINT
    {
        constexpr array initial_values{
            byte{'P'}, byte{'5'}, byte{'\n'}, byte{'4'}, byte{'0'}, byte{'0'}, byte{' '}, byte{'3'}, byte{'0'}, byte{'0'},
            byte{'\n'}, byte{'2'}, byte{'5'}, byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsTrue(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p6) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'6'}, byte{'\n'}, byte{'4'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'3'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'2'}, byte{'5'},  byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsTrue(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p8_returns_false) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'8'}, byte{'\n'}, byte{'4'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'3'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'2'}, byte{'5'},  byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p6_bad_max_value_returns_false) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'6'}, byte{'\n'}, byte{'4'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'3'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'0'}, byte{'0'},  byte{'0'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p6_bad_max_width_returns_false) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'6'}, byte{'\n'}, byte{'0'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'3'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'2'}, byte{'5'},  byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p6_bad_max_height_returns_false) // NOLINT
    {
        constexpr array initial_values{byte{'P'},  byte{'6'}, byte{'\n'}, byte{'4'}, byte{'0'},
                                       byte{'0'},  byte{' '}, byte{'0'},  byte{'0'}, byte{'0'},
                                       byte{'\n'}, byte{'2'}, byte{'5'},  byte{'5'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsFalse(result);
    }

    TEST_METHOD(is_decodable_pnm_file_for_p7) // NOLINT
    {
        constexpr array initial_values{
            byte{'P'}, byte{'7'}, byte{'\n'}, byte{'W'}, byte{'I'}, byte{'D'}, byte{'T'}, byte{'H'}, byte{' '}, byte{'2'},
            byte{'0'}, byte{'0'}, byte{'\n'}, byte{'H'}, byte{'E'}, byte{'I'}, byte{'G'}, byte{'H'}, byte{'T'}, byte{' '},
            byte{'1'}, byte{'0'}, byte{'0'}, byte{'\n'}, byte{'D'}, byte{'E'}, byte{'P'}, byte{'T'}, byte{'H'}, byte{' '},
            byte{'4'}, byte{'\n'}, byte{'M'}, byte{'A'}, byte{'X'}, byte{'V'}, byte{'A'}, byte{'L'}, byte{' '}, byte{'2'},
            byte{'5'}, byte{'5'}, byte{'\n'}, byte{'T'}, byte{'U'}, byte{'P'}, byte{'L'}, byte{'T'}, byte{'Y'}, byte{'P'},
            byte{'E'}, byte{' '}, byte{'R'}, byte{'G'}, byte{'B'}, byte{'_'}, byte{'A'}, byte{'L'}, byte{'P'}, byte{'H'},
            byte{'A'}, byte{'\n'}, byte{'E'}, byte{'N'}, byte{'D'}, byte{'H'}, byte{'D'}, byte{'R'}, byte{'\n'}};
        const com_ptr stream{create_memory_stream(initial_values)};

        const bool result{is_decodable_pnm_file(stream.get())};
        Assert::IsTrue(result);
    }

    TEST_METHOD(parse_pam_rgb) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 100\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 3\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header{reader};

        Assert::AreEqual(100U, header.height);
        Assert::AreEqual(200U, header.width);
        Assert::AreEqual(static_cast<USHORT>(255U), header.MaxColorValue);
        Assert::IsTrue(image_type::rgb == header.image_type);
    }

    TEST_METHOD(parse_pam_rgb_alpha) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 100\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 4\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header{reader};

        Assert::AreEqual(100U, header.height);
        Assert::AreEqual(200U, header.width);
        Assert::AreEqual(static_cast<USHORT>(255U), header.MaxColorValue);
        Assert::IsTrue(image_type::rgba == header.image_type);
    }

    TEST_METHOD(parse_pam_rgb_missing_required_height_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 4\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;


        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_rgb_missing_required_width_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 100\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 4\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;


        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_rgb_missing_required_depth_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 100\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;


        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_bad_height_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 0\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 4\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;

        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_bad_width_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 0\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 4\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;

        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_bad_depth_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 255\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 0\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;

        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }

    TEST_METHOD(parse_pam_bad_max_value_returns_error) // NOLINT
    {
        std::vector<char> source;
        std::string str1 = "P7\n";
        source.insert(source.end(), str1.begin(), str1.end());
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "HEIGHT 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "WIDTH 200\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "MAXVAL 0\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "DEPTH 2\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "TUPLTYPE RGB_ALPHA\n";
        source.insert(source.end(), str1.begin(), str1.end());
        str1 = "ENDHDR\n";
        source.insert(source.end(), str1.begin(), str1.end());

        const com_ptr stream{create_memory_stream(source.data(), source.size())};

        buffered_stream_reader reader{stream.get()};
        pnm_header header;

        const HRESULT hr{header.try_parse(reader)};
        Assert::AreEqual(WINCODEC_ERR_BADHEADER, hr);
    }



};
