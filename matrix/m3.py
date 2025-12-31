import random
import time
import shutil
import sys

# Matrix characters
CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*"

def random_char():
    return random.choice(CHARS)

def get_terminal_size():
    size = shutil.get_terminal_size((80, 25))
    return size.columns, size.lines

def clear_screen():
    # ANSI escape sequence to clear terminal
    print("\033[2J\033[H", end='')

class Column:
    def __init__(self, height):
        self.head_pos = random.randint(0, height)
        self.length = random.randint(5, 15)
        self.speed = random.randint(1, 3)
        self.counter = 0

def main():
    random.seed()
    WIDTH, HEIGHT = get_terminal_size()
    columns = [Column(HEIGHT) for _ in range(WIDTH)]
    screen = [[' ' for _ in range(WIDTH)] for _ in range(HEIGHT)]
    brightness = [[0 for _ in range(WIDTH)] for _ in range(HEIGHT)]

    try:
        while True:
            WIDTH, HEIGHT = get_terminal_size()
            if len(screen) != HEIGHT or len(screen[0]) != WIDTH:
                screen = [[' ' for _ in range(WIDTH)] for _ in range(HEIGHT)]
                brightness = [[0 for _ in range(WIDTH)] for _ in range(HEIGHT)]
                columns = [Column(HEIGHT) for _ in range(WIDTH)]
            
            clear_screen()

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
                screen[head_y][x] = random_char()
                brightness[head_y][x] = col.length

                # Fade trail and occasional glitch
                for y in range(HEIGHT):
                    if brightness[y][x] > 0:
                        brightness[y][x] -= 1
                        if random.randint(0, 50) == 0:
                            screen[y][x] = random_char()
                    else:
                        screen[y][x] = ' '

            # Print the screen
            for y in range(HEIGHT):
                for x in range(WIDTH):
                    b = brightness[y][x]
                    if b > 0:
                        # Use ANSI green shades
                        shade = 82 if b > 3 else 28
                        print(f"\033[38;5;{shade}m{screen[y][x]}\033[0m", end='')
                    else:
                        print(' ', end='')
                print()

            time.sleep(0.05)
    except KeyboardInterrupt:
        print("\033[0m")
        sys.exit()

if __name__ == "__main__":
    main()