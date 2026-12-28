export module semantic_blocked;
export struct Item {
  void *operator new(decltype(sizeof(0))) = delete;
};
