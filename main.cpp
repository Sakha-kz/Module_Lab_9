#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>


class AudioSystem {
public:
    void TurnOn() { std::cout << "Audio system is turned on.\n"; }
    void SetVolume(int level) { std::cout << "Audio volume is set to " << level << ".\n"; }
    void TurnOff() { std::cout << "Audio system is turned off.\n"; }
};

class VideoProjector {
public:
    void TurnOn() { std::cout << "Video projector is turned on.\n"; }
    void SetResolution(const std::string& res) { std::cout << "Video resolution is set to " << res << ".\n"; }
    void TurnOff() { std::cout << "Video projector is turned off.\n"; }
};

class LightingSystem {
public:
    void TurnOn() { std::cout << "Lights are turned on.\n"; }
    void SetBrightness(int level) { std::cout << "Lights brightness is set to " << level << ".\n"; }
    void TurnOff() { std::cout << "Lights are turned off.\n"; }
};


class HomeTheaterFacade {
private:
    AudioSystem& audio;
    VideoProjector& video;
    LightingSystem& lights;
public:
    HomeTheaterFacade(AudioSystem& a, VideoProjector& v, LightingSystem& l)
        : audio(a), video(v), lights(l) {}

    void StartMovie() {
        std::cout << "\n Preparing to start the movie \n";
        lights.TurnOn();
        lights.SetBrightness(5);
        audio.TurnOn();
        audio.SetVolume(8);
        video.TurnOn();
        video.SetResolution("HD");
        std::cout << "Movie started.\n";
    }

    void EndMovie() {
        std::cout << "\n Shutting down movie \n";
        video.TurnOff();
        audio.TurnOff();
        lights.TurnOff();
        std::cout << "Movie ended.\n";
    }
};




class FileSystemComponent {
protected:
    std::string name;
public:
    FileSystemComponent(const std::string& n) : name(n) {}
    virtual ~FileSystemComponent() = default;

    virtual void Display(int depth) const = 0;

    virtual void Add(std::shared_ptr<FileSystemComponent> component) {
        throw std::logic_error("Cannot add to this component");
    }

    virtual void Remove(std::shared_ptr<FileSystemComponent> component) {
        throw std::logic_error("Cannot remove from this component");
    }
};


class File : public FileSystemComponent {
public:
    File(const std::string& n) : FileSystemComponent(n) {}

    void Display(int depth) const override {
        std::cout << std::string(depth, '-') << " File: " << name << "\n";
    }
};


class Directory : public FileSystemComponent {
private:
    std::vector<std::shared_ptr<FileSystemComponent>> children;
public:
    Directory(const std::string& n) : FileSystemComponent(n) {}

    void Add(std::shared_ptr<FileSystemComponent> component) override {
        children.push_back(component);
    }

    void Remove(std::shared_ptr<FileSystemComponent> component) override {
        children.erase(std::remove(children.begin(), children.end(), component), children.end());
    }

    void Display(int depth) const override {
        std::cout << std::string(depth, '-') << " Directory: " << name << "\n";
        for (const auto& child : children)
            child->Display(depth + 2);
    }
};



int main() {
    std::cout << " ПАТТЕРН ФАСАД \n";
    AudioSystem audio;
    VideoProjector video;
    LightingSystem lights;

    HomeTheaterFacade homeTheater(audio, video, lights);
    homeTheater.StartMovie();
    std::cout << "Enjoy your movie!\n";
    homeTheater.EndMovie();

    std::cout << "\n ПАТТЕРН КОМПОНОВЩИК \n";

    auto root = std::make_shared<Directory>("Root");
    auto file1 = std::make_shared<File>("File1.txt");
    auto file2 = std::make_shared<File>("File2.txt");
    auto subDir = std::make_shared<Directory>("SubDirectory");
    auto subFile1 = std::make_shared<File>("SubFile1.txt");

    root->Add(file1);
    root->Add(file2);
    subDir->Add(subFile1);
    root->Add(subDir);

    root->Display(1);

    return 0;
}