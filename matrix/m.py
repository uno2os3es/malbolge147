import random
import time
import shutil
import sys

# Matrix characters
CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#$%^&*"

# Generate a random character
def random_char():
    return random.choice(CHARS)

# Get terminal size
def get_terminal_size():
    size = shutil.get_terminal_size((80, 25))
    return size.columns, size.lines

# Clear screen
def clear_screen():
    print("\033[2J\033[H", end='')

# Set text color (green shades)
def set_color(shade):
    print(f"\033[38;5;{shade}m", end='')

# Column structure
class Column:
    def __init__(self, height):
        self.head_pos = random.randint(0, height)
        self.length = random.randint(5, 15)
        self.speed = random.randint(1, 3)
        self.counter = 0

def main():
    random.seed()
    WIDTH, HEIGHT = get_terminal_size()
    
    # Initialize columns
    columns = [Column(HEIGHT) for _ in range(WIDTH)]
    
    # Screen buffer: tuple (char, brightness)
    screen = [[(' ', 0) for _ in range(WIDTH)] for _ in range(HEIGHT)]

    try:
        while True:
            WIDTH, HEIGHT = get_terminal_size()
            if len(screen) != HEIGHT or len(screen[0]) != WIDTH:
                screen = [[(' ', 0) for _ in range(WIDTH)] for _ in range(HEIGHT)]
                if len(columns) != WIDTH:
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
                screen[head_y][x] = (random_char(), col.length)

                # Fade trail and glitch
                for y in range(HEIGHT):
                    char, brightness = screen[y][x]
                    if brightness > 0:
                        brightness -= 1
                        if random.randint(0, 50) == 0:
                            char = random_char()
                        screen[y][x] = (char, brightness)
                    else:
                        screen[y][x] = (' ', 0)
            
            # Print screen buffer
            for y in range(HEIGHT):
                for x in range(WIDTH):
                    char, brightness = screen[y][x]
                    if brightness > 0:
                        shade = 82 if brightness > 3 else 28
                        set_color(shade)
                        print(char, end='')
                    else:
                        print(' ', end='')
                print()
            
            time.sleep(0.05)
    except KeyboardInterrupt:
        print("\033[0m")
        sys.exit()

if __name__ == "__main__":
    main()