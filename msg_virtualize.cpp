#include <memory>
#include <vector>

#include "msglib.h"

struct MsgBase 
{
    virtual void speak() = 0;
    virtual void happy() = 0;
    virtual ~MsgBase() = default;
    virtual std::shared_ptr<MsgBase> clone() const = 0;

    using Ptr = std::shared_ptr<MsgBase>;
};

template <class Msg>
struct MsgImpl : MsgBase 
{
    Msg msg;
    
    void speak() override 
    {
        msg.speak();
    }

    template <class Ts... ts>
    MsgImpl(Ts&&... ts) : msg(std::forward<Ts>(ts)...){}

    MsgBase::Ptr clone() const override 
    {
        return std::make_shared<MsgImpl<Msg>>(msg);
    }
};

template <class Msg, class... Ts>
MsgBase::Ptr make_msg(Ts&&... ts) 
{
    return std::make_shared<MsgImpl<Msg>>(std::forward<Ts>(ts)...);
}

std::vector<MsgBase::Ptr> messages;

int main() 
{
    messages.push_back(make_msg<MoveMsg>(1,2));
    messages.push_back(make_msg<JumpMsg>(5));
    messages.push_back(make_msg<SleepMsg>(10));
    messages.push_back(make_msg<ExitMsg>());

    for(const auto& msg : messages) 
    {
        msg->speak();
    }
}
