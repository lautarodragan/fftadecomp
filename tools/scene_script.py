#!/usr/bin/env python3
"""Show the scene scripts of your own ROM as text. See docs/scenes.md.

  python3 tools/scene_script.py --input ROM                 # list of scenes
  python3 tools/scene_script.py --input ROM 2 3             # two scenes
  python3 tools/scene_script.py --input ROM --battle        # battle events
  python3 tools/scene_script.py --input ROM --uses LoadMap  # where a command is used
"""
import argparse
from pathlib import Path
import struct

# Name and operands of each command, in the order of gSceneCommands (0x083A7EE4).
# Operands: u unit, b byte, c signed byte, h 16 bits, s signed 16 bits, t tile (x in the low
# nibble, y in the high one), j jump (bytes to skip, counted from the next command).
COMMANDS = """
Fork thread:b to:j
ForkAnonymous to:j
EndThread
WaitThread thread:b
WaitAllThreads
StopAllThreads
Fade type:b frames:b brightness:b
FadeIn
PrepareBlend
EndBlend
SetUnitBlend unit:u mode:b
Blend front:b back:b frames:b
LoadMap map:b
CloseMap
ShowMap on:b
Talk text:b unit:u place:b
SetTalkTime frames:h
ShowCaption text:b
ShowNotice text:b
GameOver
WaitOperation unused:b
Wait frames:b
WaitLong frames:h
EndScene next:b
RunScreen screen:b
Jump to:j
SetFlag flag:h value:b
SetSaveByte index:h value:b
QueueScene scene:h
SetStoryPhase phase:b
GoToArea area:b
CreateUnit unit:u tile:t facing:b mode_flag:b job:b
PlaceUnit unit:u tile:t facing:b visible:b
PlaceClanUnit unit:u place:b
RemoveUnit unit:u
ShowUnit unit:u
HideUnit unit:u
TurnUnit unit:u facing:b still:b
FaceUnit unit:u target:u
AnimateUnit unit:u animation:h go_on:b
ResetUnitPose unit:u
SetUnitSpriteFacing unit:u facing:b
HealUnit unit:u
FadeUnitColors unit:u from:b to:b frames:b
TurnUnitToStone unit:u on:b frames:b
SetUnitStatus unit:u status:b value:b
NudgeUnit unit:u dx:s dy:s dheight:s
MoveUnitToTile unit:u x:b y:b
SetUnitSpriteFlag unit:u which:b value:b
SetUnitPose unit:u animation:h frame:b
ResetUnitColors unit:u
SpawnUnit unit:u beside:u x1:b y1:b x2:b y2:b x3:b y3:b
RememberUnit who:b slot:b
RecallUnit slot:b as:u
OfferRecruit unit:b
MarkUnitGone unit:u
RaiseUnit unit:u dheight:s timed:b amount:h
SlideUnit unit:u dx:s dy:s timed:b amount:h
SlideUnitToTile unit:u x:c y:c timed:b amount:h
Nothing3B a:b b:b c:b d:b e:b f:b g:b
Nothing3C a:b b:b c:b d:b e:b
WalkUnit unit:u dx:s dy:s facing:b timed:b amount:h
WalkUnitToTile unit:u x:c y:c facing:b timed:b amount:h
MakePath from:t to:t path:b
MakePathFromUnit unit:u to:t path:b
FollowPath unit:u path_speed:b backwards:b
FollowPaths unit:u first_last:b speed:b
JoinPaths a_b:b to:b
FollowStoredPath unit:u path:b unused:b speed_backwards:b
LoadPath stored:h path:b
CameraToUnit unit:u how:b amount:b
CameraTo x:s y:s how:b amount:b
SetMapMode mode:b
EndBattle ended:b
LoadMissionUnits
PlayMusic song:b
PlaySound sound:h channel:b
FadeVolume volume:b frames:h channels:b
PlaceMissionUnits
SetTeamReady team:b ready:b
ShowMissionTitle kind:b
PauseBattle
CleanUpAfterBattle
SetMissionOfScene scene:h
SetWeather weather:b
ShakeMap a:b b:b c:b d:b
StopShake
OpenEffects
CloseEffects
SetEffectUnit unit:u
PlayEffect effect:b
WaitEffect
PlayGateOpening times:h
SetJudgePlace x:b y:b
SummonJudge
WarpUnit unit:u
LoseKnockedOutUnits
LeaveLinkBattle
ShowPicture frames_before:h fade_in:b picture:b frames:h fade_out:b wait:b
ClearScreenLayer
JumpIfInClan unit:u to:j
JumpIfFlag flag:h to:j
JumpIfUnitFlag unit:u bit:b to:j
JumpIfClanLevelAbove level:b to:j
JumpIfInArea area:b to:j
JumpIfClansTalk to:j
JumpIfOtherClanTalks to:j
Nothing6B
JumpIfUnitCanTalk unit:u to:j
JumpIfGoalIsLeader to:j
JumpIfLinkBattle to:j
JumpIfHpAbove unit:u amount:b to:j
JumpIfNobodyCanTalk to:j
JumpIfYes to:j
""".split("\n")[1:-1]
BATTLE_COMMANDS = """
End
Jump to:j
SetFlag flag:h value:b
SetSaveByte index:h value:b
JumpIfFlag flag:h to:j
QueueScene scene:h
JumpIfUnitFit unit:u to:j
JumpIfUnitTurn unit:u turn:b to:j
JumpIfMission mission:h to:j
JumpIfHpAtLeast unit:u amount:b to:j
JumpIfInClan unit:u to:j
JumpIfTurnsTotal turns:b to:j
JumpIfInArea area:b to:j
JumpIfInAreaAgain area:b to:j
JumpIfRememberedLeaderOut to:j
JumpIfAbility320 to:j
JumpIfNoEnemyLeft to:j
""".split("\n")[1:-1]
# RunBattleEvents: each group has one script for each bank of scenes, MISSION_REPORT only one.
MOMENTS = ("arrival in an area", "day on the map", "report of a mission", "turn", "ability",
           "end of action, 5", "end of action, 6", "victory")
SIZES = {"u": 1, "b": 1, "c": 1, "t": 1, "h": 2, "s": 2, "j": 2}

SCENE_TABLE = 0xA19970      # {bank, script, text bank, unused} for each scene
SCENE_BANKS = 0x9A5D54       # offsets of banks; a bank starts with offsets of its scripts
BATTLE_SCRIPTS = 0xA1A908   # offsets of 8 groups; a group starts with offsets
SCENES = (0xA19D18 - SCENE_TABLE) // 4


def parse(lines):
    table = []
    for line in lines:
        name, *fields = line.split()
        table.append((name, [f.split(":") for f in fields]))
    return table


def size(command):
    return 1 + sum(SIZES[kind] for _, kind in command[1])


def read(rom, at, table):
    name, fields = table[rom[at]]
    at += 1
    values = []
    for field, kind in fields:
        raw = rom[at:at + SIZES[kind]]
        at += SIZES[kind]
        value = int.from_bytes(raw, "little", signed=kind in "cs")
        values.append((field, kind, value))
    return name, values, at


def walk(rom, start, table, ends):
    """All commands that can be reached from the start, and the targets of jumps."""
    todo, lines, labels = [start], {}, set()
    while todo:
        at = todo.pop()
        while at not in lines:
            if rom[at] >= len(table):
                lines[at] = (f"?? {rom[at]:02X}", [], at + 1)
                break
            line = lines[at] = read(rom, at, table)
            for _, kind, value in line[1]:
                if kind == "j":
                    target = line[2] + (value + 0x8000) % 0x10000 - 0x8000
                    labels.add(target)
                    todo.append(target)
            if line[0] in ends:
                break
            at = line[2]
    return lines, labels


def show(rom, start, table, ends):
    lines, labels = walk(rom, start, table, ends)
    for at in sorted(lines):
        name, values, end = lines[at]
        if at in labels:
            print(f"L{at - start:04X}:")
        words = []
        for field, kind, value in values:
            if kind == "j":
                value = f"L{end + (value + 0x8000) % 0x10000 - 0x8000 - start:04X}"
            elif kind == "t":
                value = f"({value & 15},{value >> 4})"
            elif kind == "u":
                value = "speaker" if value == 255 else f"#{value - 128}" if value > 127 else value
            words.append(f"{field}={value}")
        print(f"  {at - start:04X}  {name:22}", " ".join(words))


def scene_start(rom, scene):
    bank, script, text, _ = rom[SCENE_TABLE + 4 * scene:SCENE_TABLE + 4 * scene + 4]
    if bank == 0:
        return None
    at = SCENE_BANKS + struct.unpack_from("<I", rom, SCENE_BANKS + 4 * bank - 4)[0]
    return at + struct.unpack_from("<I", rom, at + 4 * script)[0]


def battle_scripts(rom):
    word = lambda at: struct.unpack_from("<H", rom, at)[0]
    groups = word(BATTLE_SCRIPTS) // 2
    for group in range(groups):
        base = BATTLE_SCRIPTS + word(BATTLE_SCRIPTS + 2 * group)
        index, end = 0, 0x10000
        while 2 * index < end:                       # the offsets end where the first script starts
            offset = word(base + 2 * index)
            end = min(end, offset)
            yield group, index, base + offset
            index += 1


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--input", required=True, type=Path, help="your ROM")
    p.add_argument("--battle", action="store_true", help="the battle event scripts")
    p.add_argument("--uses", metavar="COMMAND", help="list the scenes that use a command")
    p.add_argument("scenes", nargs="*", type=lambda s: int(s, 0))
    args = p.parse_args()
    rom = args.input.read_bytes()
    table = parse(COMMANDS)
    for number, command in enumerate(table):
        assert size(command) == rom[0x3A7EE4 + 6 * number], command
    if args.battle:
        for group, index, at in battle_scripts(rom):
            print(f"{MOMENTS[group]}, scene bank {index}")
            show(rom, at, parse(BATTLE_COMMANDS), ("End", "Jump"))
        return
    ends = ("EndThread", "EndScene", "Jump")
    if args.uses:
        if args.uses not in [name for name, _ in table]:
            p.error("no such command; the names are in docs/scenes.md")
        for scene in range(SCENES):
            if scene_start(rom, scene) is None:
                continue
            lines, _ = walk(rom, scene_start(rom, scene), table, ends)
            for at in sorted(lines):
                if lines[at][0] == args.uses:
                    print(f"scene {scene:3}  ", *(f"{f}={v}" for f, _, v in lines[at][1]))
        return
    for scene in args.scenes:
        print(f"scene {scene} at 0x{0x8000000 + scene_start(rom, scene):08X}, "
              f"text bank {rom[SCENE_TABLE + 4 * scene + 2]}")
        show(rom, scene_start(rom, scene), table, ends)
    if not args.scenes:
        for scene in range(SCENES):
            at = scene_start(rom, scene)
            if at is not None:
                bank, script, text, other = rom[SCENE_TABLE + 4 * scene:SCENE_TABLE + 4 * scene + 4]
                print(f"{scene:3} at 0x{0x8000000 + at:08X}  script {bank}.{script}  text bank {text}")


if __name__ == "__main__":
    main()
