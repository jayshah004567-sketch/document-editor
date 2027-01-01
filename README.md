# Document Editor (C++)

A small console document editor that demonstrates object-oriented design. It builds a document from text, new lines, tabs and image placeholders, prints it, and saves it to `document.txt`.

## Classes

| Class | Role |
|---|---|
| `DocumentElement` | Common base with `render()` |
| `TextElement`, `ImageElement`, `NewLineElement`, `TabSpaceElement` | Types of content |
| `Document` | Holds and renders the elements |
| `Persistance` | Storage interface |
| `FileStorage` | Saves to `document.txt` |
| `DBStorage` | Placeholder, not implemented yet |
| `DocumentEditor` | Adds content, renders and saves |

## Run

```bash
clang++ code_fixed.cpp -o code
./code
```

## Build as WebAssembly

Needs Emscripten and Node.js.

```bash
em++ code_fixed.cpp -o code.js -sNODERAWFS=1
node code.js
```

## Web version

Open `document_editor.html` in a browser. It repeats the editor logic in JavaScript and can preview pictures. It downloads TXT, PDF or Word files. PDF and Word include pictures and need an internet connection; TXT holds only picture names.

For keyboard input in the terminal, build `code_input.cpp` instead.

## Output

```
Hello,Jay's World!
this is a real-world document editor example.
	Idented text after a tab space.
[Image: picture.jpg]
document saved to document.txt
```

## Known limitations

- The rendered text is cached, so content added after the first render is not shown or saved.
- Objects created with `new` are never deleted.
- The C++ version shows images as text placeholders only.
