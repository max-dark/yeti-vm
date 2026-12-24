#pragma once


namespace vm::core
{

struct DeviceInterface
{
    virtual void run_step();

    virtual ~DeviceInterface();
};

} // namespace vm::core
