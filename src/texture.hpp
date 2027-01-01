#pragma once

class Texture {
public:
    Texture(const char* file_path);
    Texture(Texture&&);
    Texture(const Texture&) = delete;
    Texture& operator=(Texture&&);
    Texture& operator=(const Texture&) = delete;
    ~Texture();

    void bind(unsigned int unit) const;

private:
    unsigned int _texture;

    void release() noexcept;
};
