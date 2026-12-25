enum { extra = 0 };
struct X { enum { value = 21 }; };
int peer() { return X::value; }
