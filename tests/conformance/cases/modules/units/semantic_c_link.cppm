export module semantic_c_link;

extern "C" {
export int c_add(int a, int b = 2) { return a + b; }
export int c_mul(int a, int b);
}

int c_mul(int a, int b) { return a * b; }
