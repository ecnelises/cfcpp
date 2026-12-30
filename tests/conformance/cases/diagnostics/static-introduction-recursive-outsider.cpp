/* cf-test
purpose = "Reject access to the private set by a non-member caller."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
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
  template<class, class, class...> friend class Node;
  using Parent = Node<Top, Start, int, long>;
  using Parent::read;
  static int read(Tag<Start>) { return 40; }

public:
  static int run() { return read(Tag<long>{}); }
};
int main() { return Top::read(Tag<long>{}); } // cf-fail
