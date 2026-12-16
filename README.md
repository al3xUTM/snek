# snek
A simple game of snake, made in C.

# Features
**Controls**\
Main menu:
> Up/Down - navigate the menu\
> Left/Right - change the speed from normal to FAST or the other way around\
> Enter - start the game

In game:
> Arrow keys - move the snek, you cannot turn 180 degrees\
> P - pause the game

Gameover screen:
> Enter - back to main menu\
> R - quick restart in your current mode

**Collision**\
Snake will collide with screen borders rather than pass through them.\
The snake will also collide with it's own tail (obviously!).

**Difficulty**\
Your starting speed is slow, but it increases when you eat food and increase your score.\
The speed increases at **5**, **10** and **20** score.\
Playing in FAST mode will set your starting speed beyond the maximum you can get in normal mode. It will not increase further.

**High Scores**\
Once you achieve a high score, it is saved as a Hiscore.snake file in the same directory as the executable, and the number in the main menu is updated.

# Tests

| | |
|:---|:---|
| ✅ | Try opposite direction keys and rapid turns between two ticks. |
| ✅ | Grow the snake past its initial capacity to verify no segment is lost or corrupted. |
| ✅ | Run the game under a memory checker through several restarts and confirm there are no leaks or invalid accesses. |
| ✅ | Eat several foods and verify that the body stays ordered and grows once per food. |
| ✅ | Hit every wall and deliberately collide with the body. |
| ✅ | Test entering a tail cell that is being vacated. |
| ❌ | Use a nearly full board to verify food placement and the full-board win condition. |
| ✅ | Pause, resume, lose, and restart; confirm that the score, length, and speed reset. |
| ✅ | Start with no high-score file, save a new record, restart the program, and test malformed file contents. |

# Memory Leak Test\
Memory usage was tested with a header-only library, available at https://github.com/namantam1/memory-leak-detector .\
Result, as printed in the console after a 20-score game:
```
/*========= SUMMARY =========*/
  Total allocations      49
  Total Free             49
  Total Memory allocated 3516 bytes
  Total Memory freed     3516 bytes
  Memory Leaked          0 bytes
```
