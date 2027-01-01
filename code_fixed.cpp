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
            Persistance* persistance = new FileStorage();

            DocumentEditor* editor = new DocumentEditor(document, persistance);

            editor->addText("Hello,Jay's World!");
            editor->addNewLine();
            editor->addText("this is a real-world document editor example.");
            editor->addNewLine();
            editor->addTabSpace();
            editor->addText("Idented text after a tab space.");
            editor->addNewLine();
            editor->addImage("picture.jpg");

            cout << editor->renderDocument() << endl;

            editor->saveDocument();

            return 0;
        }