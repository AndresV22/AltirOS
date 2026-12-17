#include "be_constobj.h"

static be_define_const_map_slots(m_builtin_map) {
    { be_const_key(classof, 20), be_const_int(4) },
    { be_const_key(str, 13), be_const_int(6) },
    { be_const_key(int, -1), be_const_int(7) },
    { be_const_key(type, -1), be_const_int(2) },
    { be_const_key(assert, -1), be_const_int(0) },
    { be_const_key(super, -1), be_const_int(1) },
    { be_const_key(number, 8), be_const_int(5) },
    { be_const_key(call, -1), be_const_int(18) },
    { be_const_key(module, 18), be_const_int(9) },
    { be_const_key(issubclass, -1), be_const_int(11) },
    { be_const_key(bytes, -1), be_const_int(17) },
    { be_const_key(bool, -1), be_const_int(19) },
    { be_const_key(__iterator__, 11), be_const_int(13) },
    { be_const_key(real, 5), be_const_int(8) },
    { be_const_key(format, -1), be_const_int(20) },
    { be_const_key(list, -1), be_const_int(14) },
    { be_const_key(isinstance, -1), be_const_int(12) },
    { be_const_key(range, -1), be_const_int(16) },
    { be_const_key(size, -1), be_const_int(10) },
    { be_const_key(classname, -1), be_const_int(3) },
    { be_const_key(map, -1), be_const_int(15) },
};

static be_define_const_map(
    m_builtin_map,
    21
);

static const bvalue __vlist_array[] = {
    be_const_func(be_baselib_assert),
    be_const_func(be_baselib_super),
    be_const_func(be_baselib_type),
    be_const_func(be_baselib_classname),
    be_const_func(be_baselib_classof),
    be_const_func(be_baselib_number),
    be_const_func(be_baselib_str),
    be_const_func(be_baselib_int),
    be_const_func(be_baselib_real),
    be_const_func(be_baselib_module),
    be_const_func(be_baselib_size),
    be_const_func(be_baselib_issubclass),
    be_const_func(be_baselib_isinstance),
    be_const_func(be_baselib_iterator),
    be_const_class(be_class_list),
    be_const_class(be_class_map),
    be_const_class(be_class_range),
    be_const_class(be_class_bytes),
    be_const_func(l_call),
    be_const_func(l_bool),
    be_const_func(be_str_format),
};

static be_define_const_vector(
    m_builtin_vector,
    __vlist_array,
    21
);
