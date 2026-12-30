/* cf-test
purpose = "Retain the naming class through dependent base pack substitution."
clauses = ["class.friend", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct Tag {};
template<class Top, class Prev, class... Rest> class Node;
template<class Top, class Prev> class Node<Top, Prev> {
protected:
  static int read();
};
template<class Top, class Prev, class A, class... As>
class Node<Top, Prev, A, As...> : public Node<Top, A, As...> {
  using Parent = Node<Top, A, As...>;

protected:
  using Parent::read;
  static int read(Tag<A>) { return Top::read(Tag<Prev>{}) + 1; }
};
struct Start {};
template<class... T> struct Top : private Node<Top<T...>, Start, T...> {
private:
  template<class, class, class...> friend class Node;
  using Parent = Node<Top<T...>, Start, T...>;
  using Parent::read;
  static int read(Tag<Start>) { return 40; }

public:
  static int run() { return read(Tag<long>{}); }
};
int main() { return Top<int, long>::run(); }
