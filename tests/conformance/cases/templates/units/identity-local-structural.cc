static int value;
struct Ref { int *p; };
template<Ref R> int read() { return *R.p; }
int peer() { value = 30; return read<Ref{&value}>(); }
