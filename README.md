# QWERTY effect analyzer

## Brief description
Reads a text file and prints the relative frequencies of each English alphabet letter within it,
 as well as the split between left- and right-hand typing on the following keyboard
 layouts:  
- QWERTY
- Dvorak
- Colemak
- Workman
- Alphabetical
  
## Usage
Run the executable using:  
`./qwerty [OPTIONS] [FILEPATH]`
> FILEPATH is optional. If provided, it will be interpreted as a relative path.
> If not, standard input will be read.

-c, --case  
> Specifies that the output should also contain information about the uppercase/
> lowercase split of the text.

--help
> Print this message and exit.
  
## Motivation
I learned about the [QWERTY effect](https://en.wikipedia.org/wiki/Qwerty_effect) some years
 ago, in which right-handed words are seen in a more positive light than left-handed ones due
 to their ease of typing by the world's right-handed majority. I thought it would be fun to
 write a program that scrutinizes text files for their "handedness". Particularly, I wanted
 to observe the handedness of documents that were written on paper versus those likely written
 on computers.
  
## Design decisions
- "Left-hand keys" were mapped for all keyboard layouts to the leftmost five letter spaces
 in each letter row of a standard US QWERTY keyboard.
- Lowercase and uppercase letters are separated by default in the frequency analysis,
 allowing the caller to choose whether to combine them or keep them separate.
- All data structures hide their fields in an effort to follow best practices of keeping
 implementation details private.
- Analysis data structures are meant to build upon each other, so cased_t contains a
 handed_t * as one of its fields.
  
## Future improvements
- This program is simplistic, as it blindly takes in any type of file and reads it byte-by-byte. 
 Concurrency may be added to the file reading loop in the future.
- Additional analysis structures and functions may be added as well, building off of those existing
 in the same manner that cased_t does.
- If the program functionality grows, a command-line parser library may become preferable.
