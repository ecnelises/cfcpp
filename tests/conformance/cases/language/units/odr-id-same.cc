template<class T = int> struct Box;
template<class T = Box<>> using Value = int;
inline Box<>* ptr = nullptr;
inline Value<> check() { return sizeof(Box<>*) ? 21 : 0; }
int peer() { return check(); }
