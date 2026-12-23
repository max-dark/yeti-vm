/// instruction handler interfaces
#pragma once

#include "vm_base_types.hxx"
#include "vm_opcode.hxx"
#include "vm_interface_hart.hxx"

namespace vm
{

/// Handler interface
struct HandlerInterface
{
    using ptr = std::shared_ptr<HandlerInterface>;
    virtual ~HandlerInterface() = default;

    using address_t = HartInterface::address_t;

    struct InstructionId
    {
        const opcode::opcode_t mask;
        const opcode::opcode_t func;

        bool operator==(const InstructionId& other) const = default;

        struct Hash
        {
            auto operator()(const InstructionId& id) const -> std::size_t
            {
                return std::hash<std::uint64_t>{}((std::uint64_t{id.mask} << 32u) | std::uint64_t{id.func});
            }
        };
    };

    /// get ID of instruction handled by this object
    [[nodiscard]]
    virtual const InstructionId& getId() const = 0;

    /// get opcode group ID
    [[nodiscard]]
    virtual opcode::opcode_t getGroupId() const = 0;

    /// get instruction mnemonic
    [[nodiscard]]
    virtual std::string_view mnemonic() const = 0;

    /// disassembly arguments
    [[nodiscard]]
    virtual std::string disassemblyArgs(opcode::opcode_t code) const = 0;
    /// get encoding type
    [[nodiscard]]
    virtual opcode::BaseFormat getEncodingFormat() const = 0;

    /**
     * execute instruction
     * @param vm pointer to Hart implementation
     * @param current instruction code
     *
     * @return address to go
     */
    virtual address_t exec(HartInterface* vm, opcode::opcode_t current) const = 0;
};

/**
 * generic implementation of OPCODE handler
 * @tparam BaseGroupId OPCODE group ID
 * @tparam Format encoding format
 * @tparam OpMask mask for OP ID
 * @tparam OpFunc value for OP ID
 */
template
<
        opcode::OpcodeType BaseGroupId,
        opcode::BaseFormat Format,
        opcode::opcode_t OpMask,
        opcode::opcode_t OpFunc
>
struct GenericHandler : public HandlerInterface
{
    static_assert((OpMask & OpFunc) == OpFunc, "Wrong OpMask/OpFuncPair");
    [[nodiscard]]
    const InstructionId& getId() const final
    {
        static const InstructionId id{
            .mask = OpMask,
            .func = OpFunc
        };

        return id;
    }

    [[nodiscard]]
    opcode::opcode_t getGroupId() const final
    {
        return BaseGroupId;
    }

    [[nodiscard]]
    std::string_view mnemonic() const override
    {
        auto code = opcode::OpcodeType{getGroupId()};
        return opcode::get_op_id(code);
    }
    [[nodiscard]]
    std::string disassemblyArgs(opcode::opcode_t code) const override
    {
        return opcode::to_hex(opcode::get_bits(code, 8, 32));
    }
    [[nodiscard]]
    opcode::BaseFormat getEncodingFormat() const final
    {
        return Format;
    }
};

struct HandlerRegistryInterface
{
    using HandlerPtr = const HandlerInterface*;

    /// find handler by instruction code
    /// @return nullptr if not found
    [[nodiscard]]
    virtual HandlerPtr find_handler(opcode::opcode_t code) const = 0;

    virtual ~HandlerRegistryInterface();
};

template<class Handler>
concept HandlerImplementation = std::is_base_of_v<vm::HandlerInterface, Handler>;

/**
 * registry of instruction handlers
 */
struct HandlerRegistry: public HandlerRegistryInterface
{
    using HandlerPtr = const HandlerInterface*;
    using HandlerId = HandlerInterface::InstructionId;
    using HandlerMap = std::unordered_map<HandlerId, HandlerInterface::ptr, HandlerId::Hash>;

    /**
     * register handler by type
     * @tparam Handler
     * @return true on success
     */
    template<HandlerImplementation Handler>
    [[nodiscard]]
    inline bool register_handler()
    {
        static_assert(std::is_base_of_v<HandlerInterface, Handler>, "Wrong type of Handler");
        static_assert(not std::is_abstract_v<Handler>, "Handler is abstract");
        return register_handler(std::make_shared<Handler>());
    }
    /// register handler by pointer
    /// @return false if same ID already registered
    [[nodiscard]]
    bool register_handler(HandlerInterface::ptr handler);

    /// find handler by instruction code
    /// @return nullptr if not found
    [[nodiscard]]
    HandlerPtr find_handler(opcode::opcode_t code) const override;

    /// handlers container
    HandlerMap handlers;
};


} // namespace vm
