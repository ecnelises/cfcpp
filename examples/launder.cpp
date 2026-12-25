#include <new>

struct Box {
  int value;
};

int main() {
  const Box *old = new const Box{7};
  new (const_cast<Box *>(old)) const Box{42};
  const Box *current = std::launder(old);
  int result = current->value;
  delete current;
  return result;
}
