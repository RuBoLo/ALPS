/*
  ALPS, an open-source library for astrophotographic image processing
  Copyright (C) 2026 Stefano De Angelis

  ALPS is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  ALPS is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef ALPS_FITS_H
#define ALPS_FITS_H

#include <fitsio.h>
#include <utility>

#include "alps/types.h"

namespace ALPS
{

class FitsCard
{
public:
    FitsCard() = default;
    FitsCard(std::string keyword, std::string value, std::string comment) :
        _keyword(std::move(keyword)),
        _value(std::move(value)),
        _comment(std::move(comment))
    {}

    [[nodiscard]] const std::string& keyword() const noexcept { return _keyword; }
    [[nodiscard]] const std::string& value() const noexcept { return _value; }
    [[nodiscard]] const std::string& comment() const noexcept { return _comment; }

private:
    std::string _keyword;
    std::string _value;
    std::string _comment;
};

class FitsHeader
{
public:
    FitsHeader() = default;
    FitsHeader(std::vector<FitsCard> cards) : _cards(std::move(cards)) {}

    [[nodiscard]] const std::vector<FitsCard>& cards() const noexcept { return _cards; }

private:
    std::vector<FitsCard> _cards;
};

class FitsFile
{
public:
    explicit FitsFile(const Path& path);

    ~FitsFile();

    FitsFile(const FitsFile&) = delete;
    FitsFile& operator=(const FitsFile&) = delete;

    FitsFile(FitsFile&& other) noexcept : _fptr(std::exchange(other._fptr, nullptr)) {}

    FitsFile& operator=(FitsFile&& other) noexcept
    {
        if (this != &other)
        {
            if (_fptr)
            {
                int status = 0;
                fits_close_file(_fptr, &status);
            }

            _fptr = std::exchange(other._fptr, nullptr);
        }

        return *this;
    }

    [[nodiscard]] fitsfile* fptr() const noexcept { return _fptr; }
    [[nodiscard]] FitsHeader& header() noexcept { return _header; }
    [[nodiscard]] Pixels& pixels() noexcept { return _pixels; }

    void load_header();
    void load_data();

private:
    fitsfile* _fptr = nullptr;
    FitsHeader _header;
    Pixels _pixels;
};

inline FitsFile load_fits(const Path& path)
    {
        FitsFile fitsfile = FitsFile(path);
        fitsfile.load_header();
        return fitsfile;
    }

} // namespace ALPS

#endif // #ifndef ALPS_FITS_H