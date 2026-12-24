struct X { int n; };
template <X V> const X *address() { return &V; }
const X *other() { return address<X{42}>(); }
