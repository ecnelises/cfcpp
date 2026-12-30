/* cf-test
purpose = "Grant the recursive callers access individually."
clauses = ["class.friend", "temp.friend"]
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
struct Top : private Node<Top, Start, int, long> {
private:
  friend class Node<Top, int, long>;
  friend class Node<Top, Start, int, long>;
  using Parent = Node<Top, Start, int, long>;
  using Parent::read;
  static int read(Tag<Start>) { return 40; }

public:
  static int run() { return read(Tag<long>{}); }
};
int main() { return Top::run(); }
