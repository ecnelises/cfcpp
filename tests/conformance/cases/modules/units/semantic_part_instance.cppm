export module semantic_part_instance;
export import :core;

export using Num = Box<int>;
export int use(Num n) { return n.value + 2; }
