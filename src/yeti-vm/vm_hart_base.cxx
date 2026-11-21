#include "vm_hart_base.hxx"

namespace vm::unstable
{

void hart_base::halt()
{
}

void hart_base::jump_abs(address_t dest)
{
    set_pc(dest);
}

void hart_base::jump_to(offset_t value)
{
    jump_abs(get_pc() + value);
}

void hart_base::jump_if(bool condition, offset_t value)
{
    if (condition) jump_to(value);
}

void hart_base::jump_if_abs(bool condition, address_t value)
{
    if (condition) jump_abs(value);
}

void hart_base::syscall()
{
}

void hart_base::debug()
{
}

void hart_base::control_get(address_t csr_id, register_t &value)
{
}

void hart_base::control_set(address_t csr_id, register_t value)
{
}

void hart_base::barrier()
{
}

void hart_base::read_memory(address_t from, uint8_t size, register_t &value)
{
}

void hart_base::write_memory(address_t from, uint8_t size, register_t value)
{
}

void hart_base::set_register(register_no r, register_t value)
{
    if (r == zero) return;
    reg.at(r) = value;
}

register_t hart_base::get_register(register_no r) const
{
    return r == zero ? 0: reg.at(r);
}

register_t hart_base::get_pc() const
{
    return pc_reg;
}

void hart_base::set_pc(register_t value)
{
    pc_reg = value;
}
} // namespace vm::unstable
