#include "vm_interface_handler.hxx"
#include "vm_utility.hxx"

namespace vm
{
HandlerRegistryInterface::~HandlerRegistryInterface() = default;

bool HandlerRegistry::register_handler(HandlerInterface::ptr handler)
{
    auto& id = handler->getId();
    auto [it, ok] = handlers.try_emplace(id, handler);

    return ok;
}

HandlerRegistry::HandlerPtr HandlerRegistry::find_handler(const opcode::opcode_t code) const
{
    for (const auto&[id, ptr]: handlers)
    {
        if (id.func == (code & id.mask))
        {
            return ptr.get();
        }
    }

    return nullptr;
}
} // namespace vm
