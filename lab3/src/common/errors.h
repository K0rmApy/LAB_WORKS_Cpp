#pragma once

#include <stdexcept>
#include <string>

// Базовый класс всех ошибок программы. У каждого типа свой код завершения.
class SoundProcessorError : public std::runtime_error {
public:
    SoundProcessorError(const std::string& message, int exitCode)
        : std::runtime_error(message), exitCode_(exitCode) {}

    int exitCode() const { return exitCode_; }

private:
    int exitCode_;
};

// Неверные аргументы командной строки.
class ArgumentError : public SoundProcessorError {
public:
    explicit ArgumentError(const std::string& message) : SoundProcessorError(message, 1) {}
};

// Не удалось открыть, прочитать или записать файл.
class FileError : public SoundProcessorError {
public:
    explicit FileError(const std::string& message) : SoundProcessorError(message, 2) {}
};

// Файл не является корректным WAV.
class WavFormatError : public SoundProcessorError {
public:
    explicit WavFormatError(const std::string& message) : SoundProcessorError(message, 3) {}
};

// Корректный WAV, но его формат не поддерживается.
class UnsupportedFormatError : public SoundProcessorError {
public:
    explicit UnsupportedFormatError(const std::string& message) : SoundProcessorError(message, 4) {}
};

// Ошибки в файле конфигурации.
class ConfigError : public SoundProcessorError {
public:
    explicit ConfigError(const std::string& message, int exitCode = 5)
        : SoundProcessorError(message, exitCode) {}
};

class UnknownConverterError : public ConfigError {
public:
    explicit UnknownConverterError(const std::string& message) : ConfigError(message, 6) {}
};

class ConverterArgumentError : public ConfigError {
public:
    explicit ConverterArgumentError(const std::string& message) : ConfigError(message, 7) {}
};
