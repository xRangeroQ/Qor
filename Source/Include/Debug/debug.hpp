// Include
#pragma once
#include <string>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <streambuf>

// Debug
class Debug : public std::streambuf
{
    private:
        std::streambuf* screen_buffer;

        bool enabled = false;
        bool isNewLine = true;
        bool tempEnabled = false;

        std::string prefix;

    protected:
        int overflow(int ch) override
        {
            if (ch == traits_type::eof()) return traits_type::not_eof(ch);
            
            if (enabled || tempEnabled)
            {
                if (enabled && isNewLine && ch != '\n')
                { Timestamp(); screen_buffer->sputn(prefix.c_str(), prefix.size()); isNewLine = false; }

                if (ch == '\n') { isNewLine = true; tempEnabled = false; }
            } else return ch;

            return screen_buffer->sputc(ch);
        }

    public:
        inline void Initialize(std::streambuf* buffer, const std::string &Prefix, bool isDebugEnabled)
        { screen_buffer = buffer; prefix = "[ " + Prefix + " ] "; enabled = isDebugEnabled; std::cout.rdbuf(this);  }

        inline void SetEnabled(const bool &Status)
        { enabled = Status; }

        inline void SetTempEnabled()
        { tempEnabled = true; }

        inline void SetPrefix(const std::string& NewPrefix)
        { prefix = "[ " + NewPrefix + " ] "; }

        inline void Clear()
        { if (screen_buffer) std::cout.rdbuf(screen_buffer); }

        inline void Timestamp()
        {
            time_t now = time(nullptr);
            tm* nowTm = localtime(&now);

            std::stringstream ss;
            ss << "[ " << std::put_time(nowTm, "%Y-%m-%d %H:%M:%S") << " ] ";

            std::string timestamp = ss.str();
            screen_buffer->sputn(timestamp.data(), timestamp.size());
        }

        ~Debug() { Clear(); }
};