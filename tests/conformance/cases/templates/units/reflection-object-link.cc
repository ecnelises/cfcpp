#include <meta>
using namespace std::meta;
struct Tag { info key; };
template<Tag> struct Box { int value; };
int use(Box<Tag{^^long}> x) { return x.value; }
