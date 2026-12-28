#include <meta>
using namespace std::meta;
template<class T> struct Box { T value; };
Box<int> *forward(Box<int> *p) { return p; }
