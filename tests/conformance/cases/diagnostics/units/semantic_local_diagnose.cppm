export module semantic_local_diagnose;
export template<class T> struct Box;
template<class T> struct Box<T *> { T value; };
export template<class T> concept HasField = requires(Box<T> &t) { t.value; };
export template<class T> requires HasField<T> int get() { return 42; }
