import turtle
import colorsys
import math

# Setup screen
screen = turtle.Screen()
screen.bgcolor("black")
screen.title("Turtle Spiral Particle Effect")
screen.setup(width=800, height=800)
screen.tracer(0)  # Turn off animation for smoother drawing

# Create a turtle
t = turtle.Turtle()
t.hideturtle()
t.speed(0)
t.penup()

# Parameters
num_particles = 200
radius = 300
angle_step = 137.5  # Golden angle
hue = 0

# Generate spiral positions using golden angle
positions = []
for i in range(num_particles):
    r = radius * math.sqrt(i / num_particles)
    theta = i * angle_step
    x = r * math.cos(math.radians(theta))
    y = r * math.sin(math.radians(theta))
    positions.append((x, y))

# Draw loop
while True:
    t.clear()
    for i, (x, y) in enumerate(positions):
        # Dynamic rotation
        angle = math.radians((i * 5 + hue) % 360)
        new_x = x * math.cos(angle) - y * math.sin(angle)
        new_y = x * math.sin(angle) + y * math.cos(angle)

        # Color based on hue
        color = colorsys.hsv_to_rgb((hue/360 + i/num_particles) % 1, 1, 1)
        t.goto(new_x, new_y)
        t.dot(8, (color[0], color[1], color[2]))  # Draw particle

    hue = (hue + 1) % 360
    screen.update()