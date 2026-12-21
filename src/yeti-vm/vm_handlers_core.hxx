#pragma once

#include "vm_interface_handler.hxx"

namespace vm::rv32core
{

inline constexpr opcode::opcode_t NoFunc3 = 1 << 4;
inline constexpr opcode::opcode_t NoFunc7 = 1 << 7;

inline constexpr opcode::opcode_t MaskFunc3 = 0b00000111 << opcode::Encoder::f3_offset;
inline constexpr opcode::opcode_t MaskFunc7 = 0b01111111 << opcode::Encoder::f7_offset;
constexpr opcode::opcode_t make_mask(
opcode::opcode_t func3,
opcode::opcode_t func7) {
        opcode::opcode_t mask = opcode::mask_value<0, 7>;
        if (func3 != NoFunc3)
                mask |= MaskFunc3;
        if (func7 != NoFunc7)
            mask |= MaskFunc7;
    return mask;
}


constexpr opcode::opcode_t make_func(
        opcode::OpcodeType opType,
        opcode::opcode_t func3,
        opcode::opcode_t func7)
{

    opcode::opcode_t func = opType;
    if (func3 != NoFunc3)
        func |= func3 << opcode::Encoder::f3_offset;
    if (func7 != NoFunc7)
        func |= func7 << opcode::Encoder::f7_offset;
    return func;
}

template
<
        opcode::OpcodeType BaseGroupId,
        opcode::BaseFormat Format,
        opcode::opcode_t Func3 = NoFunc3,
        opcode::opcode_t Func7 = NoFunc7
>
struct RV32CoreHandler: public GenericHandler<BaseGroupId, Format, make_mask(Func3, Func7), make_func(BaseGroupId, Func3, Func7)>
{
    HartInterface::address_t exec(HartInterface* hart, opcode::opcode_t instr) const override {
        const opcode::Decoder decoder{instr};

        exec(hart, &decoder);

        return next_pc(hart, &decoder);
    }

    virtual void exec(HartInterface* vm, const opcode::Decoder* current) const = 0;

    virtual HartInterface::address_t next_pc(HartInterface* vm, const opcode::Decoder* /*current*/) const
    {
        return vm->get_pc() + sizeof(opcode::Decoder);
    }

    [[nodiscard]]
    virtual std::string disassemblyArgs(const opcode::Decoder* code) const = 0;

    [[nodiscard]]
    std::string disassemblyArgs(const opcode::opcode_t code) const override
    {
        const opcode::Decoder decoder{code};

        return disassemblyArgs(&decoder);
    }
};
} // namespace vm::rv32core
