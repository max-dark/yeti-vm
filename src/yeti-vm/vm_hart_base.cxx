#include "vm_hart_base.hxx"

namespace vm::unstable
{

void HartBase::halt()
{
}

void HartBase::syscall()
{
}

void HartBase::debug()
{
}

void HartBase::control_get(address_t csr_id, register_t &value)
{
}

void HartBase::control_set(address_t csr_id, register_t value)
{
}

void HartBase::barrier()
{
}

void HartBase::read_memory(address_t from, uint8_t size, register_t &value)
{
}

void HartBase::write_memory(address_t from, uint8_t size, register_t value)
{
}

void HartBase::set_register(register_no r, register_t value)
{
    reg.at(r) = value;
    reg[zero] = 0;
}

register_t HartBase::get_register(register_no r) const
{
    return r == zero ? 0: reg.at(r);
}

register_t HartBase::get_pc() const
{
    return pc_reg;
}

void HartBase::set_pc(register_t value)
{
    pc_reg = value;
}
} // namespace vm::unstable
