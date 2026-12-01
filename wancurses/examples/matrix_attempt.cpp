#include <ncurses.h> /* ncurses.h includes stdio.h */
#include <string.h>
#include <atomic>
#include <chrono>
#include <clocale>
#include <locale>
#include <random>
#include <thread>
#include <vector>

// Global flag to signal the thread to stop
static std::atomic<bool> stop_thread{ false };

// Number of brightness levels for fading effect (0 = darkest, NUM_FADE_LEVELS-1 = brightest)
static const int NUM_FADE_LEVELS = 10;

// Matrix-style characters (katakana, latin letters, numbers)
// Note: For proper UTF-8 support with ncurses wide chars, we need to use wchar_t
static const char* matrix_chars_utf8 =
    "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン0123456789ABCDEFGHIJKL"
    "MNOPQRSTUVWXYZ";

// Per-column random number generator to avoid contention
thread_local std::mt19937 local_rng{ std::random_device{}() };

// Mutex to protect shared ncurses operations
static std::mutex curses_mutex;

/**
 * Convert a UTF-8 substring starting at position `pos` to a wide character.
 * Returns the wide character and advances `pos` by the number of bytes consumed.
 */
wchar_t utf8_to_wchar(const char* str, size_t& pos)
{
    wchar_t wc      = 0;
    mbstate_t state = {};
    size_t len;

    len = mbrtowc(&wc, str + pos, MB_CUR_MAX, &state);
    if (len == (size_t)-1 || len == (size_t)-2)
    {
        // Conversion error or incomplete sequence
        return L'?';
    }

    pos += len;
    return wc;
}

/**
 * Get a random wide character from the UTF-8 matrix chars string.
 */
wchar_t get_random_matrix_char(std::mt19937& rng)
{
    static std::vector<wchar_t> wide_chars;
    static bool initialized = false;

    if (!initialized)
    {
        size_t pos     = 0;
        size_t str_len = strlen(matrix_chars_utf8);

        while (pos < str_len)
        {
            wchar_t wc = utf8_to_wchar(matrix_chars_utf8, pos);
            if (wc != L'?')
            {
                wide_chars.push_back(wc);
            }
            else
            {
                // Skip invalid character
                pos++;
            }
        }
        initialized = true;
    }

    if (wide_chars.empty())
    {
        return L'*';  // Fallback
    }

    std::uniform_int_distribution<size_t> dist(0, wide_chars.size() - 1);
    return wide_chars[dist(rng)];
}

// A space cchar_t for clearing positions
static cchar_t ch_space;

/**
 * Represents a single "drop" of characters falling in a column.
 */
struct Drop
{
    int head_row;          // Row position of the brightest character (head)
    int length;            // Length of the trail behind the head
    int speed;             // Lower = faster (updates per row advance)
    std::vector<wchar_t> trail_chars;  // Characters in the trail

    Drop() : head_row(0), length(5), speed(2) {}
};

/**
 * State for a single column's matrix rain animation.
 */
struct ColumnState
{
    int column;                  // The x value representing the column to use
    std::vector<Drop> drops;     // Multiple drops falling in this column
    int max_row;                 // Cached max row (updated periodically)

    ColumnState() : column(0), max_row(24) {}
    ColumnState(int col, int rows) : column(col), max_row(rows) {}
};

/**
 * Thread function to manage a column of the matrix animation.
 * Each thread operates on its own column (x value).
 */
void column_thread_func(ColumnState& col_state)
{
    // Initialize drops for this column with random offsets and speeds
    const int num_drops_per_column = 3;
    std::uniform_int_distribution<int> speed_dist(1, 4);    // Speed: 1-4 (lower is faster)
    std::uniform_int_distribution<int> length_dist(5, 20);  // Trail length: 5-20 chars
    std::uniform_int_distribution<int> row_dist(-30, 0);    // Initial offset for staggered start

    col_state.drops.reserve(num_drops_per_column);
    for (int d = 0; d < num_drops_per_column; ++d)
    {
        Drop drop;
        drop.head_row = row_dist(local_rng);   // Start at random negative rows for staggered entry
        drop.length   = length_dist(local_rng);
        drop.speed    = speed_dist(local_rng);

        // Pre-fill trail characters
        drop.trail_chars.resize(drop.length);
        for (int t = 0; t < drop.length; ++t)
        {
            drop.trail_chars[t] = get_random_matrix_char(local_rng);
        }

        col_state.drops.push_back(std::move(drop));
    }

    // Per-drop update counter to vary speeds
    std::vector<int> drop_counters(col_state.drops.size(), 0);

    // Randomize sleep duration slightly per iteration for organic feel
    std::uniform_int_distribution<int> sleep_dist(60, 140);

    while (!stop_thread)
    {
        {
            std::lock_guard<std::mutex> lock(curses_mutex);

            // Get current screen dimensions (refresh periodically)
            int max_row, max_col;
            getmaxyx(stdscr, max_row, max_col);
            col_state.max_row = max_row;

            // Ensure column is within bounds
            if (col_state.column >= max_col)
            {
                col_state.column = max_col - 1;
            }

            for (size_t d = 0; d < col_state.drops.size(); ++d)
            {
                Drop& drop = col_state.drops[d];

                // Only advance this drop if its counter has reached its speed threshold
                drop_counters[d]++;
                if (drop_counters[d] < drop.speed)
                {
                    continue;  // Skip this frame for this drop
                }
                drop_counters[d] = 0;

                int head_row    = drop.head_row;
                int trail_start = std::max(0, head_row - static_cast<int>(drop.trail_chars.size()) + 1);

                // Clear the bottom-most character of the previous frame (if it's off-screen or moved)
                int prev_bottom = head_row;
                if (prev_bottom < max_row && prev_bottom >= 0)
                {
                    mvadd_wch(prev_bottom, col_state.column, &ch_space);
                }

                // Advance the head to the next row
                head_row++;
                drop.head_row = head_row;

                // If head goes off-screen, reset this drop with a new random offset and characters
                if (head_row > max_row)
                {
                    head_row = -static_cast<int>(drop.trail_chars.size());  // Reset above screen
                    drop.head_row = head_row;

                    // Randomly change some trail characters for variety
                    std::uniform_int_distribution<int> char_change_dist(0, static_cast<int>(drop.trail_chars.size()) - 1);
                    int num_changes = (local_rng() % 3) + 1;
                    for (int c = 0; c < num_changes; ++c)
                    {
                        int idx = char_change_dist(local_rng);
                        drop.trail_chars[idx] = get_random_matrix_char(local_rng);
                    }
                }

                trail_start = std::max(0, head_row - static_cast<int>(drop.trail_chars.size()) + 1);

                // Draw the trail from bottom to top (so head overwrites correctly)
                for (int t = static_cast<int>(drop.trail_chars.size()) - 1; t >= 0; --t)
                {
                    int row = head_row - t;
                    if (row < 0 || row >= max_row)
                    {
                        continue;  // Out of screen bounds
                    }

                    // Calculate brightness based on position in trail
                    // t=0 is the head (brightest), t=length-1 is the tail (darkest)
                    int brightness = NUM_FADE_LEVELS - 1 - static_cast<int>(
                        (t * NUM_FADE_LEVELS) / drop.trail_chars.size());

                    // Clamp brightness to valid range
                    if (brightness < 0) brightness = 0;
                    if (brightness >= NUM_FADE_LEVELS) brightness = NUM_FADE_LEVELS - 1;

                    wchar_t ch = drop.trail_chars[t];

                    // Create cchar_t with appropriate color pair based on brightness
                    cchar_t wc;
                    // Color pairs: 2+brightness maps to our fade levels.
                    // Pair 2+0 is darkest green, 2+(NUM_FADE_LEVELS-1) is brightest (white-ish head)
                    int color_pair = 2 + brightness;

                    setcchar(&wc, &ch, A_NORMAL | COLOR_PAIR(color_pair), 0, NULL);
                    mvadd_wch(row, col_state.column, &wc);
                }
            }

            // Refresh the screen to show changes
            refresh();
        }

        // Wait for the interval before next update (with slight randomization)
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_dist(local_rng)));
    }
}

int main()
{
    int row, col;  /* to store the number of rows and columns of the screen */

    // Set locale for UTF-8 support BEFORE initscr()
    setlocale(LC_ALL, "");

    initscr(); /* start the curses mode */
    cbreak();
    noecho();
    curs_set(0);  // Hide cursor

    // Initialize colors for matrix effect with fade levels
    if (has_colors())
    {
        start_color();
        use_default_colors();

        // Create color pairs for fading effect
        // Pair 2: darkest green on black
        // Pair 2+NUM_FADE_LEVELS-1: brightest (light green/white) on black
        for (int i = 0; i < NUM_FADE_LEVELS; ++i)
        {
            // Interpolate from dark green to bright green/white
            // i=0: very dark green, i=NUM_FADE_LEVELS-1: light green/white
            int green_intensity = (i * 256) / NUM_FADE_LEVELS;

            // For simplicity, we'll use ncurses' limited color palette
            // We can't smoothly interpolate with has_colors() default pairs,
            // so let's use distinct visible levels:
            switch (i)
            {
                case 0:  init_pair(2 + i, COLOR_BLACK,      COLOR_BLACK);  break;  // Nearly invisible
                case 1:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;  // Dark green
                case 2:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 3:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 4:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 5:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 6:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 7:  init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
                case 8:  init_pair(2 + i, COLOR_WHITE,      COLOR_BLACK);  break;  // Brighter
                case 9:  init_pair(2 + i, COLOR_WHITE,      COLOR_BLACK);  break;  // Head (white)
                default: init_pair(2 + i, COLOR_GREEN,      COLOR_BLACK);  break;
            }
        }
    }

    // Prepare the space cchar_t
    setcchar(&ch_space, L" ", A_NORMAL | COLOR_PAIR(2), 0, NULL);

    getmaxyx(stdscr, row, col); /* get the number of rows and columns */

    // Use as many column threads as screen width (one thread per column for full coverage)
    const int num_column_threads = col/2;

    // Create ColumnState objects for each thread with different x values (columns)
    std::uniform_int_distribution<int> x_dist(0, col-1);    // X position: 0 to col-1
    std::uniform_int_distribution<int> sleep_dist(60, 140);    std::vector<ColumnState> column_states;
    std::vector<std::thread> anim_threads;
    for (int i = 0; i < num_column_threads; ++i)
    {
        column_states.emplace_back(i, x_dist);
        anim_threads.emplace_back(column_thread_func, std::ref(column_states[i]));
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_dist(local_rng)));
    }

    getch();  // Wait for user input

    // Signal the threads to stop and wait for them to finish
    stop_thread = true;
    for (auto& t : anim_threads)
    {
        if (t.joinable())
        {
            t.join();
        }
    }

    endwin();

    return 0;
}
