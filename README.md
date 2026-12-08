# MP3 Tag Reader and Editor (ID3v2)

A command-line C program to read and edit ID3v2 metadata tags in `.mp3` files.

## What It Does
- **View tags (`-v`)**: Reads and prints `TIT2` (Title), `TPE1` (Artist), `TALB` (Album), `TYER` (Year), `TCON` (Genre), and `COMM` (Comment).
- **Edit tags (`-e`)**: Updates any of the supported tag frames from the command line without corrupting the MP3 audio data.
- **Help (`-h` / `--help`)**: Prints usage instructions and available flags.

## Files
- `main.c` – Parses command-line arguments and dispatches view, edit, or help mode.
- `view.c` – Checks the ID3v2 header and extracts tag frames.
- `edit.c` – Updates the target frame and recalculates its frame size via a temporary file.
- `mp3.h` – Function declarations and shared headers.

## Build and Run

Compile with `gcc`:
```bash
gcc main.c view.c edit.c -o mp3_tag
```

View tags in an MP3 file:
```bash
./mp3_tag -v sample.mp3
```

Edit a tag:
```bash
./mp3_tag -e sample.mp3 <option> "<new_value>"
```

Example:
```bash
./mp3_tag -e sample.mp3 -t "My Song Title"
```

### Edit Options
| Flag | Tag Frame | Field |
| :--- | :--- | :--- |
| `-t` | `TIT2` | Title |
| `-A` | `TPE1` | Artist |
| `-a` | `TALB` | Album |
| `-y` | `TYER` | Year |
| `-c` | `TCON` | Genre |
| `-C` | `COMM` | Comment |

## Implementation Notes
- ID3v2 headers store 4-byte frame sizes in big-endian order, which `convert_big_to_little()` and `convert_little_to_big()` convert for x86/Linux systems.
- Tag edits are written to a temporary MP3 file along with the remaining audio frames so variable-length text updates don't overwrite audio data.

## Screenshots

### View Tags
![View MP3 Tags](screenshots/view-tags.png)

### Edit Tags
![Edit MP3 Tag](screenshots/edit-tags.png)

## Author
Gowtham S — [GitHub](https://github.com/gowtham-embedded) | [LinkedIn](https://www.linkedin.com/in/gowtham-s-01b81a289/)
