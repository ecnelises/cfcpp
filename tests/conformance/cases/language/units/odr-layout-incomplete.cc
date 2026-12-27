#pragma pack(push, 1)
template<class T> struct Box { char c; T t; };
#pragma pack(pop)
static_assert(sizeof(Box<int>) == 5);
int value() { return 42; }
