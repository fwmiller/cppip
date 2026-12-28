#include "dump.h"

dump_flags::dump_flags() {
    this->clear_flags();
}

void
dump_flags::clear_flags() {
    this->flags = 0;
}

uint16_t
dump_flags::get_flags() {
    return this->flags;
}

void
dump_flags::set_flag(uint16_t flag) {
    this->flags |= flag;
}
