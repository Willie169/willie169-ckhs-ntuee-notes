uint64_t hash(const char *str) {
  uint64_t hash = 0xcbf29ce484222325ULL;
  for (char *s = str; *s != '\0'; ++s) {
    hash ^= *s;
    hash *= 0x100000001b3ULL;
  }
}
