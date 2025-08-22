#include "msglib.h"

#include <map>
#include <memory>

struct MsgBase 
{
    virtual void speak() = 0;
    virtual void load() = 0;
    virtual ~MsgBase() = default;

    using Ptr = std::shared_ptr<MsgBase>;
};

namespace load_override 
{
    void load(MoveMsg &msg) {
        std::cin >> msg.x >> msg.y;
    }

    void load(JumpMsg &msg) {
        std::cin >> msg.height;
    }

    void load(SleepMsg &msg) {
        std::cin >> msg.time;
    }

    void load(ExitMsg &) {
    }
}

template <class Msg>
struct MsgImpl : MsgBase 
{
    Msg msg;
    void speak() override
    {
        msg.speak();
    }

    void load() override 
    {
        load_override::load(msg);
    }
};

// 工厂模式
struct MsgFactory 
{
    virtual MsgBase::Ptr create() = 0;
    virtual ~MsgFactory() = default;
    
    using Ptr = std::shared_ptr<MsgFactory>;
};

template <class Msg>
struct MsgFactoryImpl : MsgFactory 
{
    MsgBase::Ptr create() override 
    {
        return std::make_shared<MsgImpl<Msg>>();
    }
};

template <class Msg>
MsgFactory::Ptr make_factory() 
{
    return std::make_shared<MsgFactoryImpl<Msg>>();
}

struct Robot 
{
    inline static const std::map<std::string, MsgFactory::Ptr> factories = {
        {"move", make_factory<MoveMsg>()},
        {"jump", make_factory<JumpMsg>()},
        {"sleep", make_factory<SleepMsg>()},
        {"exit", make_factory<ExitMsg>()}
    };

    void process() 
    {
        std::string type;
        std::cin >> type;
        try
        {
            msg = factories.at(type)->create();
        }catch(...)
        {
            std::cerr << "Unknown message type: " << type << std::endl;
        }
        msg->load();
    }

    void update() 
    {
        if(msg) 
        {
            msg->speak();
        }
    }
    MsgBase::Ptr msg;
};
