# Changes to the kit

Newest first. Each entry says what a cartridge must do when it copies this kit in.

## 2026-11-29: lifted out of Hands-on AI Lab

The framework as it stood in Hands-on AI Lab's build 0.4, split from that cartridge. Its ROM, rebuilt on the split source, was byte for byte the same in 63 of its 64 slices; the menu's slice differs because the menu's tables were put in a new order.

New in the lift:

- **A kernel of your own.** `RoomKernLo/Hi` in `cart_rooms.inc`, and `HiTail`. A cartridge **must add these two tables**, with 0 for every room that uses the kit's picture.
- **The menu takes 1 to 4 rooms**, from `NITEMS` in the cartridge's main file and `cart_menu.inc`.
- `tools/labtest.py`, `tools/run_rom.py`, `tools/harness.py`, `tools/vendor.py`, and the example cartridge.
