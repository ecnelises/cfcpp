// Regression for cleanup in an inline constructor. Keep both container
// elements incomplete until after the enclosing class and its client.
#include <forward_list>
#include <list>

struct Element;
struct Queue {
  std::forward_list<Element> pending;
  std::list<Element> done;

  Queue() {}
  ~Queue();
  int run();
};

int consume() {
  Queue queue;
  return queue.run();
}

int live;
struct Element {
  int value;
  explicit Element(int n) : value(n) { ++live; }
  Element(const Element &) = delete;
  ~Element() { --live; }
};

Queue::~Queue() = default;

int Queue::run() {
  pending.emplace_front(19);
  done.emplace_back(23);
  if (live != 2)
    return 0;
  return pending.front().value + done.back().value;
}

int main() {
  int answer = consume();
  return live ? 1 : answer;
}
