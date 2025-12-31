# Simplified Pygame particle example
import pygame
import random
import sys
import math
pygame.init()
screen = pygame.display.set_mode((800,800))
clock = pygame.time.Clock()

particles = [(400,400,random.uniform(0,2*math.pi), random.randint(2,5)) for _ in range(100)]

while True:
    screen.fill((0,0,0))
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit(); sys.exit()
    for i, (x,y,angle,speed) in enumerate(particles):
        x += math.cos(angle)*speed
        y += math.sin(angle)*speed
        pygame.draw.circle(screen, (0,255,0), (int(x),int(y)),3)
        particles[i] = (x,y,angle,speed*0.95)
    pygame.display.flip()
    clock.tick(60)