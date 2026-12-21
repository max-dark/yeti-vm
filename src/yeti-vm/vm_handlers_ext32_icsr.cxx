#include "vm_handlers_ext32_icsr.hxx"

namespace vm::rv32_ext::icsr
{
static void add_csr_instr(HandlerRegistry *r, bool& ok)
{
    ok = ok && r->register_handler<csrrw>();
    ok = ok && r->register_handler<csrrs>();
    ok = ok && r->register_handler<csrrc>();
    ok = ok && r->register_handler<csrrwi>();
    ok = ok && r->register_handler<csrrsi>();
    ok = ok && r->register_handler<csrrci>();
}

bool register_ext_icsr_set(HandlerRegistry *r)
{
    bool ok = true;

    add_csr_instr(r, ok);

    return ok;
}
} // namespace vm::rv32_ext::icsr
