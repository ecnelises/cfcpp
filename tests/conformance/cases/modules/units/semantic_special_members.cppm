export module semantic_special_members;
export struct Token {
  int value;
  explicit Token(int x = 6);
  Token(const Token &) = delete;
  ~Token();
};
export int total();
