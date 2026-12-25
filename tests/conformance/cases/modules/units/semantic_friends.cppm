export module semantic_friends;

export class Auditor;
export class Vault;
export int peek(const Vault &v);

export class Vault {
  int secret;

public:
  constexpr Vault(int s) : secret(s) {}
  friend class Auditor;
  friend int peek(const Vault &v);
};

export class Auditor {
public:
  static int inspect(const Vault &v);
};

int Auditor::inspect(const Vault &v) { return v.secret; }
int peek(const Vault &v) { return v.secret; }
