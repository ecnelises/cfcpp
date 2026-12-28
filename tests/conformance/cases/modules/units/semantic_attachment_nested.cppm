export module semantic_attachment_nested;
extern "C++" {
struct Outer {
  struct Node {
    int n;
  };
};
}
export using Alias = Outer::Node;
