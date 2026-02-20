#include "../include/druid.hpp"
#include "../include/elf.hpp"
// #include "../include/factory.hpp"
#include "../include/knight.hpp"

Knight::Knight(const std::string &name_, int x_, int y_) : NPC(name_, x_, y_) {
  type = KnightType;
}

Knight::Knight(std::istream &is) {
  is >> name;
  is >> x >> y;
  type = KnightType;
}

bool Knight::accept(const std::shared_ptr<NPC> &attacker) {
  return attacker->visit_knight(
      std::static_pointer_cast<Knight>(shared_from_this()));
}

bool Knight::visit_elf(const std::shared_ptr<Elf> &defender) { return true; }
bool Knight::visit_knight(const std::shared_ptr<Knight> &defender) {
  return false;
}
bool Knight::visit_druid(const std::shared_ptr<Druid> &defender) {
  return false;
}

void Knight::print() const { std::cout << "Knight: " << *this << std::endl; }

void Knight::save(std::ostream &os) const {
  os << KnightType << std::endl;
  NPC::save(os);
}