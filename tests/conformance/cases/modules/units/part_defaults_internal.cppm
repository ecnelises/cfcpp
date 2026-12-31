export module part_defaults_internal;
export import :core;

int read(int a = 40, int b) { return a + b; }
export int use() { return read(); }
