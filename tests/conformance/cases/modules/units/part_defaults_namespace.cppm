export module part_defaults_namespace;
export import :core;

export namespace N {
int f(int x = 40, int y) { return x + y; }
} // namespace N
