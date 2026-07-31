// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <cstdarg>
#include <cstdio>
#include <filesystem>
#include <mutex>
#include <share.h>
#include <string>

class StubLog
{
public:
    StubLog(const char* filename, unsigned long long maxBytes = 5ULL * 1024ULL * 1024ULL)
        : filename_(filename), maxBytes_(maxBytes)
    {
    }

    ~StubLog()
    {
        Close();
    }

    void Write(const char* format, ...)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        EnsureOpen();
        if (!file_) return;

        SYSTEMTIME st;
        GetLocalTime(&st);
        std::fprintf(file_, "[%04u-%02u-%02u %02u:%02u:%02u.%03u] [tid:%lu] ",
            st.wYear, st.wMonth, st.wDay,
            st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
            GetCurrentThreadId());

        va_list args;
        va_start(args, format);
        std::vfprintf(file_, format, args);
        va_end(args);
        std::fputc('\n', file_);
        std::fflush(file_);
    }

    void Close()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (file_) {
            std::fclose(file_);
            file_ = nullptr;
        }
    }

private:
    void EnsureOpen()
    {
        if (file_) return;

        std::error_code ec;
        if (std::filesystem::file_size(filename_, ec) >= maxBytes_ && !ec) {
            const std::string backup = filename_ + ".1";
            std::filesystem::remove(backup, ec);
            ec.clear();
            std::filesystem::rename(filename_, backup, ec);
        }
        file_ = _fsopen(filename_.c_str(), "a", _SH_DENYNO);
    }

    std::string filename_;
    unsigned long long maxBytes_;
    FILE* file_ = nullptr;
    std::mutex mutex_;
};
