import curses
import random
import time

# Matrix characters
CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*"

class Column:
    def __init__(self, height):
        self.head_pos = random.randint(0, height)
        self.length = random.randint(5, 15)
        self.speed = random.randint(1, 3)
        self.counter = 0

def main(stdscr):
    curses.curs_set(0)  # Hide cursor
    stdscr.nodelay(True)  # Non-blocking input
    stdscr.timeout(0)

    HEIGHT, WIDTH = stdscr.getmaxyx()
    
    # Initialize columns
    columns = [Column(HEIGHT) for _ in range(WIDTH)]
    
    # Screen buffer: tuple (char, brightness)
    screen = [[(' ', 0) for _ in range(WIDTH)] for _ in range(HEIGHT)]

    while True:
        HEIGHT, WIDTH = stdscr.getmaxyx()
        if len(screen) != HEIGHT or len(screen[0]) != WIDTH:
            screen = [[(' ', 0) for _ in range(WIDTH)] for _ in range(HEIGHT)]
            columns = [Column(HEIGHT) for _ in range(WIDTH)]
        
        stdscr.erase()

        for x in range(WIDTH):
            col = columns[x]
            col.counter += 1
            if col.counter >= col.speed:
                col.counter = 0
                col.head_pos += 1
                if col.head_pos >= HEIGHT + col.length:
                    col.head_pos = 0
                    col.length = random.randint(5, 15)
                    col.speed = random.randint(1, 3)
            
            head_y = col.head_pos % HEIGHT
            screen[head_y][x] = (random.choice(CHARS), col.length)

            # Fade trail and glitch
            for y in range(HEIGHT):
                char, brightness = screen[y][x]
                if brightness > 0:
                    brightness -= 1
                    if random.randint(0, 50) == 0:
                        char = random.choice(CHARS)
                    screen[y][x] = (char, brightness)
                else:
                    screen[y][x] = (' ', 0)
        
        # Draw screen buffer
        for y in range(HEIGHT):
            for x in range(WIDTH):
                char, brightness = screen[y][x]
                if brightness > 0:
                    # Use curses color pairs for green shades
                    if brightness > 3:
                        stdscr.addstr(y, x, char, curses.color_pair(1))
                    else:
                        stdscr.addstr(y, x, char, curses.color_pair(2))

        stdscr.refresh()
        time.sleep(0.05)

if __name__ == "__main__":
    # Initialize curses colors
    curses.initscr()
    curses.start_color()
    curses.init_pair(1, curses.COLOR_GREEN, curses.COLOR_BLACK)  # Bright green
    curses.init_pair(2, curses.COLOR_GREEN, curses.COLOR_BLACK)  # Dim green (same color, brightness handled visually)
    
    try:
        curses.wrapper(main)
    except KeyboardInterrupt:
        pass