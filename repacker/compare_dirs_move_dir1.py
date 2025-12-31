#!/data/data/com.termux/files/usr/bin/env python
import os
import shutil
from pathlib import Path

def get_top_level_dirs(directory):
    """Get only top-level subdirectories from a directory."""
    try:
        path = Path(directory)
        if not path.exists():
            print(f"Error: Directory '{directory}' does not exist")
            return set()
        
        # Get only directories (not files) at top level
        dirs = {item.name for item in path.iterdir() if item.is_dir()}
        return dirs
    except Exception as e:
        print(f"Error reading directory '{directory}': {e}")
        return set()

def write_results(only_dir1, only_dir2, common):
    """Write comparison results to three separate files."""
    # Write dirs only in dir1
    with open('only_in_dir1.txt', 'w') as f:
        f.write('\n'.join(sorted(only_dir1)))
    print(f"Written {len(only_dir1)} directories to 'only_in_dir1.txt'")
    
    # Write dirs only in dir2
    with open('only_in_dir2.txt', 'w') as f:
        f.write('\n'.join(sorted(only_dir2)))
    print(f"Written {len(only_dir2)} directories to 'only_in_dir2.txt'")
    
    # Write common dirs
    with open('common_dirs.txt', 'w') as f:
        f.write('\n'.join(sorted(common)))
    print(f"Written {len(common)} directories to 'common_dirs.txt'")

def move_directories(source_dir, dir_names, destination):
    """Move directories from source to destination."""
    dest_path = Path(destination).expanduser()
    dest_path.mkdir(parents=True, exist_ok=True)
    
    source_path = Path(source_dir)
    moved_count = 0
    
    for dir_name in dir_names:
        src = source_path / dir_name
        dst = dest_path / dir_name
        
        try:
            if src.exists() and src.is_dir():
                # Remove destination if it already exists
                if dst.exists():
                    shutil.rmtree(dst)
                shutil.move(str(src), str(dst))
                moved_count += 1
                print(f"Moved: {dir_name}")
        except Exception as e:
            print(f"Error moving '{dir_name}': {e}")
    
    return moved_count

def main():
    # Get directory paths from user
    dir2 ='/data/data/com.termux/files/usr/lib/python3.12/site-packages
    '
    dir1 ='/data/data/com.termux/files/home/isaac/venv/lib/python3.12/site-packages
    '
    
    # input("Enter path for dir1: ").strip()
  #  dir2 = input("Enter path for dir2: ").strip()
    
  #  if not dir1 or not dir2:
 #       print("Error: Both directory paths are required")
    #    return
    
    print(f"\nComparing directories:")
    print(f"  dir1: {dir1}")
    print(f"  dir2: {dir2}")
    print()
    
    # Get top-level subdirectories
    dirs1 = get_top_level_dirs(dir1)
    dirs2 = get_top_level_dirs(dir2)
    
    # Compare directories
    only_dir1 = dirs1 - dirs2
    only_dir2 = dirs2 - dirs1
    common = dirs1 & dirs2
    
    # Display summary
    print(f"Results:")
    print(f"  Only in dir1: {len(only_dir1)}")
    print(f"  Only in dir2: {len(only_dir2)}")
    print(f"  Common: {len(common)}")
    print()
    
    # Write results to files
    write_results(only_dir1, only_dir2, common)
    print()
    
    # Move directories
    print("Moving directories...")
    
    # Move dirs only in dir1
    moved1 = move_directories(dir1, only_dir1, "~/tmp/onlydir1")
    print(f"\nMoved {moved1} directories from dir1 to ~/tmp/onlydir1")
    
    # Move common dirs from dir1
    moved_common = move_directories(dir1, common, "~/tmp/common_between_dir1_and_dir2")
    print(f"Moved {moved_common} common directories to ~/tmp/common_between_dir1_and_dir2")
    
    print("\nDone!")

if __name__ == "__main__":
    main()