template<class T> struct Box;
template<class T> struct Box<T *> { int n = 20; };
int peer() { return Box<int *>{}.n; }
