int seed() { return 21; }
struct X { int read() { return seed(); } };
int peer() { return X{}.read(); }
