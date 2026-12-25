export module local_init;
extern "C" int tick();
static int count = tick();
export int first() { return count; }
