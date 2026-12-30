// The consumer can take this function's address without ever forming
// an argument. Only the provider can emit the template destructor used
// by the MS x64 callee, including the cleanup of a member subobject.
template<class T> struct Ticket;
template<class T> struct Parcel;
int inspect(Ticket<int>);
int unpack(Parcel<long>);
using Inspect = int (*)(Ticket<int>);
using Unpack = int (*)(Parcel<long>);
Inspect inspect_entry();
Unpack unpack_entry();

template<class T> struct Counter {
  T *value;
  Counter(T *p) : value(p) {}
  Counter(const Counter &) = delete;
  ~Counter() { ++*value; }
};
int consume(Counter<int>, Counter<int>);

#ifdef PROVIDER
template<class T> struct Ticket {
  T *value;
  ~Ticket() { ++*value; }
};
template<class T> struct Parcel {
  Ticket<T> ticket;
};
int inspect(Ticket<int> arg) { return *arg.value; }
int unpack(Parcel<long> arg) { return int(*arg.ticket.value); }
Inspect inspect_entry() { return &inspect; }
Unpack unpack_entry() { return &unpack; }

int consume(Counter<int> a, Counter<int> b) { return *a.value + *b.value; }
#else
int main() {
  if (inspect_entry() != &inspect || unpack_entry() != &unpack)
    return 1;
  int a = 19, b = 21;
  if (consume(Counter<int>(&a), Counter<int>(&b)) != 40)
    return 2;
  if (a != 20 || b != 22)
    return 3;
  return a + b;
}
#endif
