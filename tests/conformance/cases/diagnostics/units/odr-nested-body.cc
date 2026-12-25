template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer;
template<class T> int inspect(T) { return sizeof(Outer<>*); }
static int entry() { return inspect(1); }
static int result = entry();
