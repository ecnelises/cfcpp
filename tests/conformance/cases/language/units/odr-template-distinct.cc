namespace a { struct X {}; int pick(X) { return 20; } }
template<class T> int get(T n) { return pick(n); }
int peer() { return get(a::X{}); }
