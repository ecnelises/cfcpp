export module semantic_part_ptr_choose:core;

export int a = 42;
export int b = 0;
export int select = 0;
export int read(int *p = (select ? &a : &b));
