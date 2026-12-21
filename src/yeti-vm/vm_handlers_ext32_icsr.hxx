#pragma once

#include "vm_handlers_core.hxx"

namespace vm::rv32_ext::icsr
{
/// CSR instructions
/// @see Control and Status Register Instructions
template<opcode::opcode_t Type>
struct csr: public rv32core::RV32CoreHandler<opcode::SYSTEM, opcode::I_TYPE, Type> {
    virtual void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const = 0;
    void exec(HartInterface *vm, const opcode::Decoder* current) const override
    {
        auto src_id = current->get_rs1();
        auto dst_id = current->get_rd();
        auto csr_id = current->decode_i_u();

        return exec(vm, csr_id, src_id, dst_id);
    }

    [[nodiscard]]
    std::string disassemblyArgs(const opcode::Decoder *current) const override
    {
        auto src_id = std::string{get_register_alias(current->get_rs1())} + " (" + std::to_string(current->get_rs1()) + ")";
        auto dst_id = std::string{get_register_alias(current->get_rd())};
        auto csr_id = current->decode_i_u();

        return "csr = " + opcode::to_hex(csr_id) + ", rd = " + dst_id + ", rs = " + src_id;
    }
};

/// atomic read and write
struct csrrw : csr<0b0001> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        register_t src_val = vm->get_register(src_id);
        if (dst_id != 0)
        {
            register_t value;
            vm->control_get(csr_id, value);
            vm->set_register(dst_id, value);
        }
        vm->control_set(csr_id, src_val);
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrw";
    }
};

/// atomic read and set
struct csrrs : csr<0b0010> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        register_t value;
        register_t src_val = vm->get_register(src_id);
        vm->control_get(csr_id, value);
        vm->set_register(dst_id, value);
        if (src_id != 0)
        {
            value = value | src_val;
            vm->control_set(csr_id, value);
        }
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrs";
    }
};

/// atomic read and clear
struct csrrc : csr<0b0011> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        register_t value;
        register_t src_val = vm->get_register(src_id);
        vm->control_get(csr_id, value);
        vm->set_register(dst_id, value);
        if (src_id != 0)
        {
            value = value & (~src_val);
            vm->control_set(csr_id, value);
        }
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrc";
    }
};

/// unsigned(?) atomic read and write
struct csrrwi: csr<0b0101> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        if (dst_id != 0)
        {
            register_t value;
            vm->control_get(csr_id, value);
            vm->set_register(dst_id, value);
        }
        vm->control_set(csr_id, src_id);
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrwi";
    }
};

/// unsigned(?) atomic read and set
struct csrrsi: csr<0b0110> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        register_t value;
        vm->control_get(csr_id, value);
        vm->set_register(dst_id, value);
        if (src_id != 0)
        {
            value = value | src_id;
            vm->control_set(csr_id, value);
        }
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrsi";
    }
};

/// unsigned(?) atomic read and clear
struct csrrci: csr<0b0111> {
    void exec(HartInterface* vm, register_t csr_id, register_no src_id, register_no dst_id) const override
    {
        register_t value;
        vm->control_get(csr_id, value);
        vm->set_register(dst_id, value);
        if (src_id != 0)
        {
            register_t mask = src_id;
            value = value & (~mask);
            vm->control_set(csr_id, value);
        }
    }
    [[nodiscard]]
    std::string_view mnemonic() const final
    {
        return "csrrci";
    }
};

bool register_ext_icsr_set(HandlerRegistry *r);

} // namespace vm::rv32_ext::icsr
