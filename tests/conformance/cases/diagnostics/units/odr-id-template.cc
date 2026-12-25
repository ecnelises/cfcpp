template<class T, int V = 21> struct Box;
template<class T> int size(T) { return sizeof(Box<T>*); }
int force() { return size(1); }
