#pragma once

#include <memory>
#include <string>
#include <vector>

#include "common/sample_stream.h"

// Доступ конвертера к дополнительным входным потокам ($n).
class StreamProvider {
public:
    virtual ~StreamProvider() = default;

    // Возвращает новую копию потока с номером index (с 1), читающуюся с начала.
    virtual std::unique_ptr<SampleStream> open(std::size_t index) const = 0;
};

// Фабричный метод: каждая фабрика создаёт свой конвертер и знает его описание.
class ConverterFactory {
public:
    virtual ~ConverterFactory() = default;

    virtual std::string name() const = 0;
    virtual std::string help() const = 0;
    virtual std::unique_ptr<SampleStream> create(const std::vector<std::string>& args,
                                                 std::unique_ptr<SampleStream> input,
                                                 const StreamProvider& streams) const = 0;
};

// Все поддерживаемые конвертеры. Новый конвертер добавляется только сюда.
const std::vector<std::unique_ptr<ConverterFactory>>& converterFactories();
