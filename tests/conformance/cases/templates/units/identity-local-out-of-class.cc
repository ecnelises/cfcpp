namespace { struct Tag {}; }
template<class T> struct Box { static int n; static int tick(); };
template<class T> int Box<T>::n = 20;
template<class T> int Box<T>::tick() { return ++n; }
int peer() { return Box<Tag>::tick(); }
