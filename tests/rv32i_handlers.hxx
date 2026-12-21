#include "rv32_vm_mocks.hxx"

#include <yeti-vm/vm_opcode.hxx>
#include <yeti-vm/vm_interface_handler.hxx>
#include <yeti-vm/vm_handlers_core.hxx>
#include <concepts>
#include <ranges>

namespace tests::rv32i
{
using tests::rv32_vm::MockVM;
using vm::register_t;
using vm::register_no;

using GroupId = vm::opcode::OpcodeType;
using Format = vm::opcode::BaseFormat;
using vm::opcode::Decoder;
using vm::opcode::Encoder;
using Code = vm::opcode::opcode_t;
using ExtId = Code;

using RegId = vm::register_no;
using RegAlias = vm::RegAlias;
using Address = vm::HartInterface::address_t;
using Offset = vm::HartInterface::offset_t;

using HandlerPtr = std::unique_ptr<vm::HandlerInterface>;

class RV32I_Handler : public ::testing::Test
{
protected:
    using r_bits = vm::bit_tools::bits<vm::register_t>;
    void SetUp() override
    {
    }

    void TearDown() override
    {
        ptr.reset();
    }

protected:
    using InstructionId = vm::HandlerInterface::InstructionId;
    static constexpr ExtId NoFuncA = vm::rv32core::NoFunc3;
    static constexpr ExtId NoFuncB = vm::rv32core::NoFunc7;

    template<vm::HandlerImplementation Type>
    [[nodiscard]]
    vm::HandlerInterface *create()
    {
        ptr = std::make_unique<Type>();
        return ptr.get();
    }

    [[nodiscard]]
    vm::HandlerInterface *get() const
    {
        return ptr.get();
    }
    static InstructionId make_id(GroupId groupId, Format format,
                                     ExtId extA = NoFuncA,
                                     ExtId extB = NoFuncB)
    {
        return {
            .mask = vm::rv32core::make_mask(extA, extB),
            .func = vm::rv32core::make_func(groupId, extA, extB),
        };
    }

private:
    HandlerPtr ptr;
};

} // namespace tests::rv32i
