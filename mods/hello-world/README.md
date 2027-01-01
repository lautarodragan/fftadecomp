# hello-world

The first line of a new game is now preceded by a page that says "HOLA MUNDO!".

It is the smallest mod that needs the movable-code build: the function that
prepares a dialogue, `PrepareManagedDialogText`, **grows**, and it calls an
**added** function, `WriteHelloWorld`. The text goes through the game's own
dialogue code.

- `mod.patch`: two added lines in `src/unknown/08011cd0.c`.
- `hello.c`: decides when to add the page and what it says. Change the text here.
- `text.c`, `text.h`: turn ASCII into the game's text encoding. Copy them into
  your own mod if you want to write text.

To see it: start a new game and wait for the first speech bubble. Do not press a
button before it appears.
