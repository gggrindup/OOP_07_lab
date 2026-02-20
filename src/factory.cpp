#include "../include/factory.hpp"
#include "../include/druid.hpp"
#include "../include/elf.hpp"
#include "../include/knight.hpp"

std::shared_ptr<NPC> factory(NpcType type, const std::string &name, int x,
                             int y) {
  switch (type) {
  case ElfType:
    return std::make_shared<Elf>(name, x, y);
  case KnightType:
    return std::make_shared<Knight>(name, x, y);
  case DruidType:
    return std::make_shared<Druid>(name, x, y);
  default:
    throw std::runtime_error("Unknown NpcType");
  }
}

std::shared_ptr<NPC> factory(std::istream &is) {
  int t;
  is >> t;
  NpcType type = static_cast<NpcType>(t);
  switch (type) {
  case ElfType:
    return std::make_shared<Elf>(is);
  case KnightType:
    return std::make_shared<Knight>(is);
  case DruidType:
    return std::make_shared<Druid>(is);
  default:
    throw std::runtime_error("Unknown NpcType");
  }
}