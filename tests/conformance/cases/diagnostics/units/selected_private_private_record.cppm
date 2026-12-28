export module selected_private_private_record;
struct Payload {
  int n;
};
template<class T> int size() { return sizeof(T); }
export inline int call() { return size<Payload>() + 38; }
