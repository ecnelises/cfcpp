export module part_defaults_hidden:core;

int bias() { return 2; }
export int sum(int, int = bias());
