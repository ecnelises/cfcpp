export module part_defaults_overload:core;

export int get(int, int = 2);
export int get(double) { return 1; }
