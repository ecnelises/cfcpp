export module part_defaults_effects:core;

int calls = 0;
int next() { return ++calls; }
export int read(int, int = next());
