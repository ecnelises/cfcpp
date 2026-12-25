// The first use needs an identity. The definition can arrive later.
template <class T> struct Cell;
Cell<int> *pending;
template <class Value> struct Cell {
  Value value;
};

template <class T> using Slot = Cell<T>;
template <class T>
concept Tagged = requires { typename T::tag; };
template <class T>
concept HasValue = requires(T t) { t.value; };
template <class T>
concept Readable = Tagged<T> || HasValue<T> || requires(T t) { t.get(); };

template <class T>
  requires Readable<T>
int read(T) {
  return 0;
}
template <class T>
  requires Readable<T> && HasValue<T>
int read(T item) {
  return item.value;
}

template <class T> int twice(T);
int early() { return twice(21); }

template <class U> int twice(U value) {
  Slot<U> item{value};
  return read(item) + read(item);
}
int main() { return early(); }
