export module semantic_c_callback;
extern "C" {
export int c_adjust(int n);
}
export int apply(int n) { return c_adjust(n); }
