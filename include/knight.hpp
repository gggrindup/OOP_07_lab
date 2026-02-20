#pragma once

#include "npc.hpp"
#include <memory>
#include <string>

struct Knight : public NPC {
  Knight() = default;
  Knight(const std::string &name_, int x_, int y_);
  Knight(std::istream &is);

  bool accept(const std::shared_ptr<NPC> &attacker) override;
  bool visit_elf(const std::shared_ptr<Elf> &defender) override;
  bool visit_knight(const std::shared_ptr<Knight> &defender) override;
  bool visit_druid(const std::shared_ptr<Druid> &defender) override;

  void print() const override;
  void save(std::ostream &os) const override;

  int step() const override { return 30; }
  int kill_radius() const override { return 10; }
};