namespace lib { struct X {}; }
template<class T> int get(T n) { return pick(n); }
namespace lib { static int pick(X) { return 21; } }
int peer() { return get(lib::X{}); }
