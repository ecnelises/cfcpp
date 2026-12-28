export module semantic_c_link;

extern "C" {
export int c_add(int a, int b = 2) { return a + b; }
export int c_mul(int a, int b);
export int c_count = 40;
}

extern "C" int c_mul(int a, int b) { return a * b; }
export extern "C" int *c_address() { return &c_count; }
