template<int (*F)()> int call() { return F(); }
static int f() { return 30; }
int peer() { return call<&f>(); }
