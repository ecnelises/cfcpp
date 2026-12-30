template<class T> struct Box { struct Entry { static int n; }; };
using X = Box<char>;
using E = X::Entry;
template<> int E::n = 42;
int *get() { return &X::Entry::n; }
