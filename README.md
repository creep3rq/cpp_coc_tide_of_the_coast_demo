# 海岸潮汐 (Tide of the Coast)

C++ 面向对象课程设计 —— 基于 COC 七版规则的控制台文字冒险 RPG。

## 项目简介

玩家扮演一名冒险者，在文艺复兴到启蒙时代（16-17 世纪）调查公主失踪事件。从告示牌打听消息，到旅馆招募同伴，最后在海岸之夜与邪教徒决战。

当前 Demo 实现了三幕完整流程，包含 COC D100 检定、NPC 交互与招募、回合制战斗。

## 编译

```
g++ -std=c++11 -o bnp.exe final.cpp
```

环境：Windows + g++ (MinGW) 16.1.0，C++11。

## 运行

双击 `bnp.exe`，输入角色名称后进入序幕。

- 剧情推进按 **[R]** 键
- 菜单选择输入数字后回车
- 战斗中先选行动再选目标

## 类继承结构

```
Character (基类)
├── STR CON SIZ DEX · HP=(CON+SIZ)/10 · Snapshot 存档
│
├── Player
│   └── 9项技能 · 道具 · SAN值 · 技能上限90
│
├── NPC (对话基类)
│   ├── SoldierNPC     (士兵 DC=60)
│   ├── PoorNPC        (穷人 DC=30)
│   ├── RangerNPC      (游侠 DC=50)
│   ├── InnkeeperNPC   (旅店老板 DC=40)
│   ├── TravelerBNPC   (旅客B·商人 DC=30, 可招募)
│   └── TravelerANPC   (旅客A·骑士 DC=60, 须先提公主)
│
└── Enemy
    └── attackAction() · selectTarget()
```

## 核心机制

- **COC 7th 属性**：STR/CON/SIZ/DEX/EDU/INT 骰子生成，HP 公式计算
- **D100 检定**：四级判定（大失败/失败/成功/困难成功/极难成功）
- **话术对抗**：effectiveSkill = 玩家话术 - NPC_DC + 50
- **队友 AI**：半血 50% 概率急救，否则攻击随机敌人
- **战斗**：近战/火枪(弹夹9发)/闪避/绷带/烟雾弹/装填
- **结局**：逃离成功(赏金) / 被吞噬 / 战斗死亡

## 文件

| 文件 | 说明 |
|------|------|
| `final.cpp` | 完整源码，约 1000 行 |
| `brandnewproject.pptx` | 答辩 PPT，16 页 |
| `类继承图.html` | SVG 类图 |
| `1030425109_桑婧雯_海岸潮汐.pdf` | 课程设计报告 |
