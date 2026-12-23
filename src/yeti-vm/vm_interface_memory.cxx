#include "vm_interface_memory.hxx"

namespace vm
{

MemoryBlock::~MemoryBlock() = default;

MemoryBusInterface::~MemoryBusInterface() = default;

bool MemoryBus::add_block(MemoryBus::value_type block)
{
    if (block->get_size() == 0)
        return false;

    const auto& k = block->get_params();
    for (const auto& pair: memory)
    {
        if (pair.first.is_overlap(k))
        {
            return false;
        }
    }
    auto [it, ok] = memory.try_emplace(block->get_params(), block);
    return ok;
}

MemoryBus::pointer
MemoryBus::find_block(MemoryBlock::address_type address, MemoryBlock::size_type size) const
{
    for (const auto& pair: memory)
    {
        if (pair.first.in_range(address, size))
        {
            return pair.second.get();
        }
    }

    return nullptr;
}

MemoryBlock::MemoryBlock(MemoryBlock::address_type address, MemoryBlock::size_type size)
    : block_params(address, size)
{}

const MemoryBlock::params &MemoryBlock::get_params() const
{
    return block_params;
}

bool GenericMemory::load(MemoryBlock::address_type address, void *dest, MemoryBlock::size_type size) const
{
    if (!get_params().in_range(address, size))
        return false;
    storage_size start_offset = get_params().offset(address);
    auto dest_ptr = static_cast<storage_type::value_type*>(dest);
    std::copy_n(data.data() + start_offset, size, dest_ptr);
    return true;
}

bool GenericMemory::store(MemoryBlock::address_type address, const void *source, MemoryBlock::size_type size)
{
    if (!get_params().in_range(address, size))
        return false;
    storage_size start_offset = get_params().offset(address);
    auto src_ptr = static_cast<storage_type::const_pointer>(source);
    std::copy_n(src_ptr, size, data.data() + start_offset);
    return true;
}

GenericMemory::GenericMemory(MemoryBlock::address_type address, MemoryBlock::size_type size)
        : MemoryBlock(address, size)
        , data(size, 0)
{}

const void *GenericMemory::get_ro(MemoryBlock::address_type address, MemoryBlock::size_type size) const
{
    if (!get_params().in_range(address, size))
        return nullptr;
    return data.data() + get_params().offset(address);
}

void *GenericMemory::get_rw(MemoryBlock::address_type address, MemoryBlock::size_type size)
{
    if (!get_params().in_range(address, size))
        return nullptr;
    return data.data() + get_params().offset(address);
}

bool MemoryBlock::params::is_overlap(MemoryBlock::address_type address, MemoryBlock::size_type size) const noexcept
{
    if (address < block_start)
    {
        auto end = address + size;
        return end >= block_start;
    }
    return in_range(address);
}

bool MemoryBlock::params::in_range(MemoryBlock::address_type address) const noexcept
{
    return (address >= block_start) && ((address - block_start) < block_size);
}

bool MemoryBlock::params::in_range(MemoryBlock::address_type address, MemoryBlock::size_type size) const noexcept
{
    if (in_range(address))
    {
        auto start = offset(address);
        return (start + size) <= block_size;
    }
    return false;
}

MemoryBlock::address_type MemoryBlock::params::offset(MemoryBlock::address_type address) const noexcept
{
    return address - block_start;
}
}//namespace vm
