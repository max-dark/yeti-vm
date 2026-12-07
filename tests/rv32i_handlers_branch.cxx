#include "rv32i_handlers.hxx"
#include <yeti-vm/vm_handlers_rv32i.hxx>

#include <ranges>

namespace tests::rv32i
{
using namespace vm::rv32i;

using vm::bit_tools::bits;
using ::testing::StrictMock;
using ::testing::_;
using ::testing::Args;
using ::testing::Return;

/**
 * branch performs jump if compare RS1 / RS2 return true
 * immediate is signed offset in multiples of 2 bytes (imm[0] == 0)
 *  addr = pc + imm
 *  throws exception if not aligned:
 *  ok = addr % 4 == 0
 *
 *  @todo rewrite with parametrized tests
 */
class RV32I_Handler_Branch
        : public RV32I_Handler
        {
protected:
    static Decoder encode(RegId rs1, RegId rs2, Offset offset, Code funcA)
    {
        return Decoder{
            Encoder::b_type(GroupId::BRANCH
                            , rs1, rs2
                            , bits<Offset>::to_unsigned(offset)
                            , funcA)
        };
    }
    static InstructionId expectedId(Code funcA)
    {
        return make_id(GroupId::BRANCH, Format::B_TYPE, funcA);
    }

    using CompareTest = bool(MockVM&, vm::register_t, vm::register_t, Offset);
    static void branch(vm::HandlerInterface* impl, Code funcA, CompareTest compareTest)
    {
        ASSERT_EQ(impl->getId(), expectedId(funcA));

        for (Offset offset: { -8, -4, 0, +4, +8 })
        {
            for (RegId rs1 = 0; rs1 < vm::register_count; ++rs1)
            {
                for (RegId rs2 = 0; rs2 < vm::register_count; ++rs2)
                {
                    MockVM::Strict mock;
                    vm::register_t rs1_value = rs1 * offset;
                    vm::register_t rs2_value = rs2 * offset;
                    auto code = encode(rs1, rs2, offset, funcA);
                    EXPECT_CALL(mock, get_register(rs1))
                            .WillRepeatedly(Return(rs1_value));
                    EXPECT_CALL(mock, get_register(rs2))
                            .WillRepeatedly(Return(rs2_value));
                    EXPECT_CALL(mock, get_pc()).WillOnce(Return(0));

                    auto taken = compareTest(mock, rs1_value, rs2_value, offset);
                    vm::HandlerInterface::address_t expected_pc = 0u + (taken ? offset : 4u);;
                    auto next_pc = impl->exec(&mock, code.code);
                    ASSERT_EQ(expected_pc, next_pc);
                }
            }
        }
    }
};

TEST_F(RV32I_Handler_Branch, IfEqual)
{
    auto test =
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return rs1 == rs2;
    });
    constexpr Code funcA = 0b0000;
    branch(create<beq>(), funcA, test);
}

TEST_F(RV32I_Handler_Branch, IfNotEqual)
{
    auto test =
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return rs1 != rs2;
    });
    constexpr Code funcA = 0b0001;
    branch(create<bne>(), funcA, test);
}

TEST_F(RV32I_Handler_Branch, IfLessSigned)
{
    auto test = 
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return r_bits::to_signed(rs1) < r_bits::to_signed(rs2);
    });
    constexpr Code funcA = 0b0100;
    branch(create<blt>(), funcA, test);
}

TEST_F(RV32I_Handler_Branch, IfGreatOrEqualSigned)
{
    auto test =
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return r_bits::to_signed(rs1) >= r_bits::to_signed(rs2);
    });
    constexpr Code funcA = 0b0101;
    branch(create<bge>(), funcA,test);
}

TEST_F(RV32I_Handler_Branch, IfLessUnsigned)
{
    auto test =
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return (rs1) < (rs2);
    });
    constexpr Code funcA = 0b0110;
    branch(create<bltu>(), funcA,test);
}

TEST_F(RV32I_Handler_Branch, IfGreatOrEqualUnsigned)
{
    auto test = 
    ([](MockVM &mock, vm::register_t rs1, vm::register_t rs2, Offset value)
    {
        return (rs1) >= (rs2);
    });
    constexpr Code funcA = 0b0111;
    branch(create<bgeu>(), funcA, test);
}

} // namespace tests::rv32i
