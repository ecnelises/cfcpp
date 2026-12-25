export module local_templates;
template<class T> static int probe(T n) { return n + 1; }
template<class T> static int state = 9;
template<class T> int available(T n) { return n; }
export int inspect();
