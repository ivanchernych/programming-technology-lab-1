#ifndef STATIONERY_H
#define STATIONERY_H

#include "BaseProduct.h"

// Канцелярия: тип, цвет, назначение, стоимость
class Stationery : public BaseProduct {
private:
    std::string type;
    std::string color;
    std::string purpose;

public:
    Stationery();
    Stationery(const std::string& type, const std::string& color,
               const std::string& purpose, double price);
    Stationery(const Stationery& other);
    ~Stationery();

    const std::string& getType() const;
    const std::string& getColor() const;
    const std::string& getPurpose() const;

    void setType(const std::string& type);
    void setColor(const std::string& color);
    void setPurpose(const std::string& purpose);

    std::string getTag() const override;
    std::string getTypeName() const override;
    void print(std::ostream& os) const override;
    void inputFromConsole() override;
    void edit() override;
    void save(std::ostream& os) const override;
    void load(std::istream& is) override;
    BaseProduct* clone() const override;

    Stationery& operator=(const Stationery& other);
    bool operator==(const Stationery& other) const;
};

#endif
