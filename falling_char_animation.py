"""
Falling Character Animation
Launches a thread that animates a character falling down the terminal screen.
"""

import threading
import time
import sys
import os


def clear_screen():
    """Clear the terminal screen."""
    os.system('cls' if os.name == 'nt' else 'clear')


def print_char_at(row: int, col: int, char: str):
    """Print a character at a specific row and column using ANSI escape codes."""
    # ANSI escape code: \033[{row};{col}H moves cursor to position
    sys.stdout.write(f"\033[{row};{col}H{char}")
    sys.stdout.flush()


def erase_char_at(row: int, col: int):
    """Erase the character at a specific position (replace with space)."""
    sys.stdout.write(f"\033[{row};{col}H ")
    sys.stdout.flush()


def falling_char_animation(
    char: str = '●',
    start_col: int = 40,
    start_row: int = 2,
    interval: float = 0.15,
    max_rows: int = 24
):
    """
    Animation thread function: drops a character from top to bottom of screen.
    
    Args:
        char: The character to animate
        start_col: Column position (1-based)
        start_row: Starting row (1-based)
        interval: Time between each drop in seconds
        max_rows: Maximum row before reset
    """
    current_row = start_row
    
    while True:
        # Print character at current position
        print_char_at(current_row, start_col, char)
        
        time.sleep(interval)
        
        # Erase character at current position (if not at the last row)
        if current_row < max_rows:
            erase_char_at(current_row, start_col)
            sys.stdout.flush()
        
        # Move to next row or reset
        current_row += 1
        if current_row > max_rows:
            current_row = start_row


def run_falling_char():
    """Convenience function to launch the animation in a background thread."""
    clear_screen()
    
    # Run for a demo with cleanup after some time
    def animate_and_stop():
        falling_char_animation(char='*', start_col=50, interval=0.1)
    
    thread = threading.Thread(target=animate_and_stop, daemon=True)
    thread.start()
    
    return thread


if __name__ == "__main__":
    print("Launching falling character animation...")
    print("Press Ctrl+C to stop.\n")
    
    try:
        thread = run_falling_char()
        
        # Keep the main thread alive
        while True:
            time.sleep(0.1)
    except KeyboardInterrupt:
        print("\nAnimation stopped.")
        clear_screen()
