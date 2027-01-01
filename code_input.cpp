#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// Abstract base class (interface) for document elements
class DocumentElement {
public:
    virtual string render() = 0;
    
};

// Concrete text element
class TextElement : public DocumentElement {
private:
    string text;

public:
    TextElement(string text) {
        this->text = text;
    }

    string render() override {
        return text;
    }
};

// Example of another element (e.g., an image)
class ImageElement : public DocumentElement {
private:
    string imagePath;

public:
    ImageElement(string imagePath) {
        this->imagePath = imagePath;
    }

    string render() override {
        return "[Image: " + imagePath + "]";
    }
};

// Document class that holds and renders all elements
class NewLineElement : public DocumentElement {
public:
    string render() override {
        return"\n";
    }
};

    class TabSpaceElement : public DocumentElement {
        public:
        string render() override {
            return"\t";
        }
    
    };

class Document {
    private:
        vector<DocumentElement*> documentElements;

        public:
        void addElement(DocumentElement* element) {
            documentElements.push_back(element);
        }

        string render() {
            string result;
            for (auto element : documentElements) {
                result += element->render();
            }
            return result;
        }
    };
    
    class Persistance {
        public: 
        virtual void save(string data) = 0;
    
    };
    class FileStorage : public Persistance {
        public:
        void save(string data) override {
            ofstream outFile("document.txt");
            if (outFile) {
                outFile << data;
                outFile.close();
                cout << "document saved to document.txt" << endl;

            }
        }
    };
    class DBStorage : public Persistance {
        public: void save(string data) override {

        }
    };
    class DocumentEditor {
        private: Document* document;
        Persistance* storage;
        string renderedDocument;

        public:
        DocumentEditor(Document* document, Persistance* storage) {
            this->document = document;
            this->storage = storage;
            
        }
        void addText(string text) {
            document->addElement(new TextElement(text));
        }
        void addImage(string imagePath) {
            document->addElement(new ImageElement(imagePath));
            }

            void addNewLine() {
                document->addElement(new NewLineElement());
            }
            void addTabSpace() {
                document->addElement(new TabSpaceElement());
            }
            string renderDocument() {
                if(renderedDocument.empty()) {
                    renderedDocument = document->render();
                }
                return renderedDocument;
            }
            void saveDocument() {
                storage->save(renderDocument());
            }
        };
        int main() {
    Document* document = new Document();
    Persistance* storage = new FileStorage();
    DocumentEditor* editor = new DocumentEditor(document, storage);

    cout << "Type your text. Commands: /tab, /image name, /done" << endl;

    string line;
    while (getline(cin, line) && line != "/done") {
        if (line == "/tab") {
            editor->addTabSpace();
            continue;
        }
        if (line.rfind("/image ", 0) == 0) {
            editor->addImage(line.substr(7));
        } else {
            editor->addText(line);
        }
        editor->addNewLine();
    }

    cout << "\n--- Your document ---\n" << editor->renderDocument() << endl;
    editor->saveDocument();
    return 0;
}
