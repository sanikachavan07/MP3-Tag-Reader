
# MP3 Tag Reader and Editor
A command-line based MP3 Tag Reader and Editor developed using the C programming language.
This project allows users to read and modify metadata information stored in MP3 audio files using ID3v2.3 tags.

# Features
- Read MP3 metadata information.
- Edit existing MP3 tag information.
- Display details such as Title, Artist, Album, Year, Composer and other supported fields.
- Handle ID3v2.3 tag format.
- Perform operations through command-line arguments.
  
# Technologies Used
- C Programming
- File Handling
- Structures
- Pointers
- Command-Line Arguments
- ID3v2.3 Metadata Format
  
# Project Structure
The project contains separate source and header files for implementing the tag reading and editing operations.

# Compilation
Compile the source files using GCC :
gcc *.c -o mp3_tag_reader

# Usage
View MP3 Tags : 
./a.out -v mp3filename
- This displays the metadata information stored in the MP3 file.

Edit MP3 Tags :
./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename
- This allows the user to modify the selected MP3 tag.
- Editing options:
1) -t : Edit Title
 2) -a : Edit Artist
 3) -A : Edit Album
 4) -m : Edit Music/Genre
 5) -y : Edit Year
 6) -c : Edit Composer

# Learning Outcomes
- Gained practical experience in file handling using C.
- Understood the structure of ID3v2.3 metadata.
- Improved knowledge of command-line argument handling.

# Author
Sanika Chavan
