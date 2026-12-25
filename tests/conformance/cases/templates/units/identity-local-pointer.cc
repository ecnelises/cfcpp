namespace { struct Tag {}; }
template<class T> int stamp() { static int n = 0; return ++n; }
int get(Tag*) { return 20; }
int peer() { return get(nullptr) + stamp<Tag*>(); }
