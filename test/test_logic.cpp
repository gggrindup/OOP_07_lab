#include "../include/druid.hpp"
#include "../include/elf.hpp"
#include "../include/factory.hpp"
#include "../include/knight.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <vector>

TEST(NpcStats, Distances) {
  Elf e("Drizzt", 0, 0);
  Knight k("Artorias", 0, 0);
  Druid d("Malorne", 0, 0);

  EXPECT_EQ(e.step(), 10);
  EXPECT_EQ(e.kill_radius(), 50);

  EXPECT_EQ(k.step(), 30);
  EXPECT_EQ(k.kill_radius(), 10);

  EXPECT_EQ(d.step(), 10);
  EXPECT_EQ(d.kill_radius(), 10);
}

TEST(FightLogic, WhoKillsWhom) {
  auto elf = std::make_shared<Elf>("Elf", 0, 0);
  auto knight = std::make_shared<Knight>("Knight", 0, 0);
  auto druid = std::make_shared<Druid>("Druid", 0, 0);

  EXPECT_TRUE(elf->accept(knight));
  EXPECT_TRUE(knight->accept(elf));
  EXPECT_TRUE(druid->accept(elf));
  EXPECT_TRUE(druid->accept(druid));

  EXPECT_FALSE(elf->accept(elf));

  EXPECT_FALSE(druid->accept(knight));
  EXPECT_FALSE(knight->accept(knight));

  EXPECT_FALSE(knight->accept(druid));
  EXPECT_FALSE(elf->accept(druid));
}

TEST(Geometry, IsClose) {
  auto knight = std::make_shared<Knight>("Knight", 0, 0);
  auto elf_1 = std::make_shared<Elf>("Elf", 0, 0);
  auto elf_2 = std::make_shared<Elf>("FarElf", 10, 0);
  auto elf_3 = std::make_shared<Elf>("CloseElf", 15, 20);

  EXPECT_TRUE(elf_1->is_close(elf_2, 10));
  EXPECT_FALSE(elf_1->is_close(elf_2, 9));

  EXPECT_TRUE(knight->is_close(elf_2, knight->kill_radius()));
  EXPECT_FALSE(knight->is_close(elf_3, knight->kill_radius()));
}

TEST(NpcMovement, ClampAndShift) {
  Elf e("E", 0, 0);
  e.move(-1000, -1000, 100, 100);
  auto [x1, y1] = e.position();
  EXPECT_EQ(x1, 0);
  EXPECT_EQ(y1, 0);

  e.move(150, 200, 100, 100);
  auto [x2, y2] = e.position();
  EXPECT_EQ(x2, 100);
  EXPECT_EQ(y2, 100);

  e.move(-5, -7, 100, 100);
  auto [x3, y3] = e.position();
  EXPECT_EQ(x3, 95);
  EXPECT_EQ(y3, 93);
}

TEST(NpcLifecycle, DieStopsAliveFlag) {
  Knight g("G", 5, 5);
  EXPECT_TRUE(g.is_alive());
  g.die();
  EXPECT_FALSE(g.is_alive());
}

TEST(Serialization, SaveLoadViaFactory) {
  std::vector<std::shared_ptr<NPC>> src = {
      std::make_shared<Elf>("E1", 1, 2),
      std::make_shared<Knight>("K1", 3, 4),
      std::make_shared<Druid>("D1", 5, 6),
  };
  std::stringstream ss;
  for (auto &p : src)
    p->save(ss);

  std::vector<std::shared_ptr<NPC>> dst;
  for (size_t i = 0; i < src.size(); ++i) {
    dst.push_back(factory(ss));
  }
  ASSERT_EQ(dst.size(), src.size());

  EXPECT_EQ(dst[0]->type, ElfType);
  EXPECT_EQ(dst[0]->name, "E1");
  EXPECT_EQ(dst[0]->position(), std::make_pair(1, 2));

  EXPECT_EQ(dst[1]->type, KnightType);
  EXPECT_EQ(dst[1]->name, "K1");
  EXPECT_EQ(dst[1]->position(), std::make_pair(3, 4));

  EXPECT_EQ(dst[2]->type, DruidType);
  EXPECT_EQ(dst[2]->name, "D1");
  EXPECT_EQ(dst[2]->position(), std::make_pair(5, 6));
}