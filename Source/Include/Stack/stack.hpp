// Include
#pragma once
#include <vector>
#include <stdexcept>

// Frame
struct Frame
{
    size_t returnAddress = 0;
    size_t baseFramePointer = 0;
};

// Stack
template <typename variable_type>
class stack
{
    private:
        std::vector<variable_type> list;
        std::vector<Frame> frameList;

        size_t stackPointer = 0;
        size_t framePointer = 0;

    public:
        stack(const int &Size = 1024)
        { list.resize(Size); }

        inline void push(const variable_type &Value) noexcept
        { list[stackPointer++] = Value; }

        inline void pop()
        { if (!stackPointer || (stackPointer < framePointer)) [[unlikely]] throw std::runtime_error("Stack underflow!"); stackPointer--; }

        inline variable_type top() const
        { return list[stackPointer - 1]; }

        inline variable_type ctop()
        { if (!stackPointer || (stackPointer < framePointer)) [[unlikely]] throw std::runtime_error("Stack underflow!"); return list[--stackPointer]; }

        inline int size() const noexcept
        { return stackPointer; }

        inline bool empty() const noexcept
        { return !stackPointer; }

        inline void enter_frame(const size_t returnAddress)
        {
            frameList.push_back({returnAddress + 1, framePointer});
            framePointer = stackPointer;
         }

        inline size_t leave_frame()
        {
            stackPointer = framePointer;
            Frame topFrame = frameList.back(); frameList.pop_back();

            framePointer = topFrame.baseFramePointer;
            return topFrame.returnAddress;
        }
};