// SPDX-FileCopyrightText: © 2026 Team CharLS
// SPDX-License-Identifier: BSD-3-Clause

module;

#include "intellisense.hpp"

export module stream_position_guard;

import std;
import <win.hpp>;
import winrt_base;

export class stream_position_guard final
{
public:
    explicit stream_position_guard(IStream* const stream) : stream_{stream}
    {
        ULARGE_INTEGER current{};
        winrt::check_hresult(stream_->Seek({}, STREAM_SEEK_CUR, &current));
        position_.QuadPart = static_cast<LONGLONG>(current.QuadPart);
    }

    stream_position_guard(const stream_position_guard&) = delete;
    stream_position_guard& operator=(const stream_position_guard&) = delete;
    stream_position_guard(stream_position_guard&&) = delete;
    stream_position_guard& operator=(stream_position_guard&&) = delete;

    ~stream_position_guard()
    {
        if (stream_)
        {
            // Best effort only: a destructor must not throw.
            std::ignore = stream_->Seek(position_, STREAM_SEEK_SET, nullptr);
        }
    }

    // Normal path: restore and report failure to the caller.
    void restore()
    {
        if (!stream_)
            return;

        IStream* const stream{std::exchange(stream_, nullptr)};
        winrt::check_hresult(stream->Seek(position_, STREAM_SEEK_SET, nullptr));
    }

private:
    IStream* stream_;
    LARGE_INTEGER position_{};
};
