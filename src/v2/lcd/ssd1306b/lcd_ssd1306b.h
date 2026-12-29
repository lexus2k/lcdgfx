/*
    MIT License

    Copyright 2019-2022 (C) Alexey Dynda

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/
/* !!! THIS FILE IS AUTO GENERATED !!! */
/**
 * @file lcd_ssd1306b.h support for LCD SSD1306B display
 */

#pragma once

#include "lcd_hal/io.h"
#include "v2/lcd/lcd_common.h"
#include "v2/lcd/base/display.h"

/**
 * @ingroup LCD_INTERFACE_API_V2
 * @{
 */

/**
 * Class implements interface functions to SSD1306B displays
 */
template <typename I> class InterfaceSSD1306B: public I
{
public:
    /**
     * Creates instance of interface to LCD display.
     *
     * @param base Reference to base class, which represents Display
     * @param dc Data/command control pin number, for i2c communication should be -1
     * @param data variable argument list, accepted by platform interface (PlatformI2c, PlatformSpi)
     */
    template <typename... Args>
    InterfaceSSD1306B(NanoDisplayBase<InterfaceSSD1306B<I>> &base, int8_t dc, Args &&... data)
        : I(data...)
        , m_dc(dc)
        , m_base(base)
    {
    }

    /**
     * @brief Sets block in RAM of lcd display controller to write data to.
     *
     * Sets block in RAM of lcd display controller to write data to.
     * For SSD1306B it uses horizontal addressing mode, while for
     * sh1106 the function uses page addressing mode.
     * Width can be specified as 0, thus the library will set the right boundary to
     * region of RAM block to the right column of the display.
     * @param x - column (left region)
     * @param y - row (top region)
     * @param w - width of the block in pixels to control
     *
     * @warning - this function initiates session (i2c or spi) and does not close it.
     *            To close session, please, call endBlock().
     */
    void startBlock(lcduint_t x, lcduint_t y, lcduint_t w);

    /**
     * Switches to the start of next RAM page for the block, specified by
     * startBlock().
     * For SSD1306B it does nothing, while for sh1106 the function moves cursor to
     * next page.
     */
    void nextBlock();

    /**
     * Closes data send operation to lcd display.
     */
    void endBlock();

    /**
     * Enables either data or command mode on SPI bus
     * @param mode 1 to enable data mode, or 0 to enable command mode
     */
    void setDataMode(uint8_t mode);

    /**
     * Starts communication with LCD display in command mode.
     * To stop communication use m_intf.end().
     */
    void commandStart();

    /**
     * Sets start line in GDRAM to begin display content with.
     * Used for hardware scrolling effects.
     * @param line start line in range 0–63
     * @see getStartLine()
     */
    void setStartLine(uint8_t line);

    /**
     * Returns the current start line offset in GDRAM.
     * @return current start line value
     * @see setStartLine()
     */
    uint8_t getStartLine();

    /**
     * Switches display back to normal (non-inverted) mode.
     * @see invertMode()
     */
    void normalMode();

    /**
     * Switches display to inverted mode. In this mode, lit pixels
     * become dark and dark pixels become lit.
     * @see normalMode()
     */
    void invertMode();

    /**
     * Sets display contrast (brightness level).
     * Higher values produce brighter output.
     * @param contrast contrast value (0–255), refer to SSD1306B datasheet
     * @see displayOn()
     */
    void setContrast(uint8_t contrast);

    /**
     * Turns off the display (enters sleep mode). Contents of
     * display RAM are preserved.
     * @see displayOn()
     */
    void displayOff();

    /**
     * Turns on the display, resuming normal output.
     * @see displayOff()
     */
    void displayOn();

    /**
     * @brief Performs horizontal flip
     *
     * Performs horizontal flip. To rotate the display by 180°,
     * use both flipHorizontal() and flipVertical().
     *
     * @param mode 0 to disable horizontal flip, 1 to enable
     * @see flipVertical()
     */
    void flipHorizontal(uint8_t mode);

    /**
     * @brief Performs vertical flip
     *
     * Performs vertical flip. To rotate the display by 180°,
     * use both flipHorizontal() and flipVertical().
     *
     * @param mode 0 to disable vertical flip, 1 to enable
     * @see flipHorizontal()
     */
    void flipVertical(uint8_t mode);

private:
    int8_t m_dc = -1;                              ///< data/command pin for SPI, -1 for i2c
    NanoDisplayBase<InterfaceSSD1306B<I>> &m_base; ///< basic lcd display support interface
    uint8_t m_startLine = 0;
};
/**
 * Class implements basic functions for 1-bit mode of SSD1306B-based displays
 */
template <typename I> class DisplaySSD1306B: public NanoDisplayOps<NanoDisplayOps1<I>, I>
{
public:
    /**
     * Creates instance of SSD1306B controller class for 1-bit mode
     *
     * @param intf interface to use
     * @param rstPin pin to use as HW reset pin for LCD display
     */
    DisplaySSD1306B(I &intf, int8_t rstPin)
        : NanoDisplayOps<NanoDisplayOps1<I>, I>(intf)
        , m_rstPin(rstPin)
    {
    }

protected:
    int8_t m_rstPin; ///< indicates hardware reset pin used, -1 if it is not required

    /**
     * Basic SSD1306B initialization
     */
    void beginDisplay();

    /**
     * Basic SSD1306B deinitialization
     */
    void endDisplay();
};

/**
 * Class implements basic functions for 1-bit mode of SSD1306B-based displays
 */
template <typename I> class DisplaySSD1306B_64x32: public DisplaySSD1306B<I>
{
public:
    /**
     * Creates instance of SSD1306B 64x32 controller class for 1-bit mode
     *
     * @param intf interface to use
     * @param rstPin pin to use as HW reset pin for LCD display
     */
    DisplaySSD1306B_64x32(I &intf, int8_t rstPin)
        : DisplaySSD1306B<I>(intf, rstPin)
    {
    }

protected:
    /**
     * Basic SSD1306B 64x32 initialization
     */
    void beginController();

    /**
     * Basic SSD1306B deinitialization
     */
    void endController();
};
#ifdef CONFIG_LCDGFX_PLATFORM_SPI
/**
 * Class implements SSD1306B 64x32 lcd display in 1 bit mode over SPI
 */
class DisplaySSD1306B_64x32_SPI: public DisplaySSD1306B_64x32<InterfaceSSD1306B<PlatformSpi>>
{
public:
    /**
     * @brief Inits 64x32 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x32 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform spi configuration. Please refer to SPlatformSpiConfig.
     */
    explicit DisplaySSD1306B_64x32_SPI(int8_t rstPin, const SPlatformSpiConfig &config = {-1, {-1}, -1, 0U, -1, -1})
        : DisplaySSD1306B_64x32(m_spi, rstPin)
        , m_spi(*this, config.dc,
                SPlatformSpiConfig{
                    config.busId, {config.cs}, config.dc, config.frequency ?: static_cast<uint32_t>(10000000), config.scl, config.sda})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformSpi> m_spi;
};
#endif

/**
 * Template class implements SSD1306B 64x32 lcd display in 1 bit mode over custom SPI implementation
 * (user-defined spi implementation). I - user custom spi class
 */
template <typename I> class DisplaySSD1306B_64x32_CustomSPI: public DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x32 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x32 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin
     * @param data variable argument list for custom user spi interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x32_CustomSPI(int8_t rstPin, int8_t dcPin, Args &&... data)
        : DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>(m_spi, rstPin)
        , m_spi(*this, dcPin, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_spi.begin();
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::endController();
        m_spi.end();
    }

private:
    InterfaceSSD1306B<I> m_spi;
};
#ifdef CONFIG_LCDGFX_PLATFORM_I2C
/**
 * Class implements SSD1306B 64x32 lcd display in 1 bit mode over I2C
 */
class DisplaySSD1306B_64x32_I2C: public DisplaySSD1306B_64x32<InterfaceSSD1306B<PlatformI2c>>
{
public:
    /**
     * @brief Inits 64x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform i2c configuration. Please refer to SPlatformI2cConfig.
     */
    explicit DisplaySSD1306B_64x32_I2C(int8_t rstPin, const SPlatformI2cConfig &config = {-1, 0x3C, -1, -1, 0U})
        : DisplaySSD1306B_64x32(m_i2c, rstPin)
        , m_i2c(*this, -1,
                SPlatformI2cConfig{config.busId, static_cast<uint8_t>(config.addr ?: 0x3C), config.scl, config.sda,
                                   config.frequency ?: 400000U})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformI2c> m_i2c;
};
#endif

/**
 * Template class implements SSD1306B 64x32 lcd display in 1 bit mode over custom I2C implementation
 * (user-defined i2c implementation). I - user custom i2c class
 */
template <typename I> class DisplaySSD1306B_64x32_CustomI2C: public DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param data variable argument list for custom user i2c interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x32_CustomI2C(int8_t rstPin, Args &&... data)
        : DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>(m_i2c, rstPin)
        , m_i2c(*this, -1, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_i2c.begin();
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::endController();
        m_i2c.end();
    }

private:
    InterfaceSSD1306B<I> m_i2c;
};
/**
 * Template class implements SSD1306B 64x32 lcd display in 1 bit mode over custom interface implementation
 * (user-defined interface implementation). I - user custom interface class.
 * This class allows to use display over 6800 and 8080 parallel interfaces
 */
template <typename I> class DisplaySSD1306B_64x32_Custom: public DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x32 lcd display over custom interface (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x32 lcd display over custom interface (based on SSD1306B controller): 1-bit mode
     * User-defined interface `I` will receive frequency (uint32_t) as first argument, and user additional args,
     * specified as data variable argument list.
     *
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin (-1 if not used)
     * @param frequency frequency in HZ, or 0 if to use default display frequency
     * @param data variable argument list for custom user interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x32_Custom(int8_t rstPin, int8_t dcPin, uint32_t frequency, Args &&... data)
        : DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>(m_custom, rstPin)
        , m_custom(*this, dcPin, frequency = frequency ? frequency : 3000000, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_custom.begin();
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x32<InterfaceSSD1306B<I>>::endController();
        m_custom.end();
    }

private:
    InterfaceSSD1306B<I> m_custom;
};
/**
 * Class implements basic functions for 1-bit mode of SSD1306B-based displays
 */
template <typename I> class DisplaySSD1306B_64x48: public DisplaySSD1306B<I>
{
public:
    /**
     * Creates instance of SSD1306B 64x48 controller class for 1-bit mode
     *
     * @param intf interface to use
     * @param rstPin pin to use as HW reset pin for LCD display
     */
    DisplaySSD1306B_64x48(I &intf, int8_t rstPin)
        : DisplaySSD1306B<I>(intf, rstPin)
    {
    }

protected:
    /**
     * Basic SSD1306B 64x48 initialization
     */
    void beginController();

    /**
     * Basic SSD1306B deinitialization
     */
    void endController();
};
#ifdef CONFIG_LCDGFX_PLATFORM_SPI
/**
 * Class implements SSD1306B 64x48 lcd display in 1 bit mode over SPI
 */
class DisplaySSD1306B_64x48_SPI: public DisplaySSD1306B_64x48<InterfaceSSD1306B<PlatformSpi>>
{
public:
    /**
     * @brief Inits 64x48 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x48 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform spi configuration. Please refer to SPlatformSpiConfig.
     */
    explicit DisplaySSD1306B_64x48_SPI(int8_t rstPin, const SPlatformSpiConfig &config = {-1, {-1}, -1, 0U, -1, -1})
        : DisplaySSD1306B_64x48(m_spi, rstPin)
        , m_spi(*this, config.dc,
                SPlatformSpiConfig{
                    config.busId, {config.cs}, config.dc, config.frequency ?: static_cast<uint32_t>(10000000), config.scl, config.sda})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformSpi> m_spi;
};
#endif

/**
 * Template class implements SSD1306B 64x48 lcd display in 1 bit mode over custom SPI implementation
 * (user-defined spi implementation). I - user custom spi class
 */
template <typename I> class DisplaySSD1306B_64x48_CustomSPI: public DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x48 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x48 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin
     * @param data variable argument list for custom user spi interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x48_CustomSPI(int8_t rstPin, int8_t dcPin, Args &&... data)
        : DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>(m_spi, rstPin)
        , m_spi(*this, dcPin, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_spi.begin();
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::endController();
        m_spi.end();
    }

private:
    InterfaceSSD1306B<I> m_spi;
};
#ifdef CONFIG_LCDGFX_PLATFORM_I2C
/**
 * Class implements SSD1306B 64x48 lcd display in 1 bit mode over I2C
 */
class DisplaySSD1306B_64x48_I2C: public DisplaySSD1306B_64x48<InterfaceSSD1306B<PlatformI2c>>
{
public:
    /**
     * @brief Inits 64x48 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x48 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform i2c configuration. Please refer to SPlatformI2cConfig.
     */
    explicit DisplaySSD1306B_64x48_I2C(int8_t rstPin, const SPlatformI2cConfig &config = {-1, 0x3C, -1, -1, 0U})
        : DisplaySSD1306B_64x48(m_i2c, rstPin)
        , m_i2c(*this, -1,
                SPlatformI2cConfig{config.busId, static_cast<uint8_t>(config.addr ?: 0x3C), config.scl, config.sda,
                                   config.frequency ?: 400000U})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformI2c> m_i2c;
};
#endif

/**
 * Template class implements SSD1306B 64x48 lcd display in 1 bit mode over custom I2C implementation
 * (user-defined i2c implementation). I - user custom i2c class
 */
template <typename I> class DisplaySSD1306B_64x48_CustomI2C: public DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x48 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x48 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param data variable argument list for custom user i2c interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x48_CustomI2C(int8_t rstPin, Args &&... data)
        : DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>(m_i2c, rstPin)
        , m_i2c(*this, -1, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_i2c.begin();
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::endController();
        m_i2c.end();
    }

private:
    InterfaceSSD1306B<I> m_i2c;
};
/**
 * Template class implements SSD1306B 64x48 lcd display in 1 bit mode over custom interface implementation
 * (user-defined interface implementation). I - user custom interface class.
 * This class allows to use display over 6800 and 8080 parallel interfaces
 */
template <typename I> class DisplaySSD1306B_64x48_Custom: public DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 64x48 lcd display over custom interface (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 64x48 lcd display over custom interface (based on SSD1306B controller): 1-bit mode
     * User-defined interface `I` will receive frequency (uint32_t) as first argument, and user additional args,
     * specified as data variable argument list.
     *
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin (-1 if not used)
     * @param frequency frequency in HZ, or 0 if to use default display frequency
     * @param data variable argument list for custom user interface.
     */
    template <typename... Args>
    DisplaySSD1306B_64x48_Custom(int8_t rstPin, int8_t dcPin, uint32_t frequency, Args &&... data)
        : DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>(m_custom, rstPin)
        , m_custom(*this, dcPin, frequency = frequency ? frequency : 3000000, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_custom.begin();
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_64x48<InterfaceSSD1306B<I>>::endController();
        m_custom.end();
    }

private:
    InterfaceSSD1306B<I> m_custom;
};
/**
 * Class implements basic functions for 1-bit mode of SSD1306B-based displays
 */
template <typename I> class DisplaySSD1306B_128x32: public DisplaySSD1306B<I>
{
public:
    /**
     * Creates instance of SSD1306B 128x32 controller class for 1-bit mode
     *
     * @param intf interface to use
     * @param rstPin pin to use as HW reset pin for LCD display
     */
    DisplaySSD1306B_128x32(I &intf, int8_t rstPin)
        : DisplaySSD1306B<I>(intf, rstPin)
    {
    }

protected:
    /**
     * Basic SSD1306B 128x32 initialization
     */
    void beginController();

    /**
     * Basic SSD1306B deinitialization
     */
    void endController();
};
#ifdef CONFIG_LCDGFX_PLATFORM_SPI
/**
 * Class implements SSD1306B 128x32 lcd display in 1 bit mode over SPI
 */
class DisplaySSD1306B_128x32_SPI: public DisplaySSD1306B_128x32<InterfaceSSD1306B<PlatformSpi>>
{
public:
    /**
     * @brief Inits 128x32 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x32 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform spi configuration. Please refer to SPlatformSpiConfig.
     */
    explicit DisplaySSD1306B_128x32_SPI(int8_t rstPin, const SPlatformSpiConfig &config = {-1, {-1}, -1, 0U, -1, -1})
        : DisplaySSD1306B_128x32(m_spi, rstPin)
        , m_spi(*this, config.dc,
                SPlatformSpiConfig{
                    config.busId, {config.cs}, config.dc, config.frequency ?: static_cast<uint32_t>(10000000), config.scl, config.sda})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformSpi> m_spi;
};
#endif

/**
 * Template class implements SSD1306B 128x32 lcd display in 1 bit mode over custom SPI implementation
 * (user-defined spi implementation). I - user custom spi class
 */
template <typename I> class DisplaySSD1306B_128x32_CustomSPI: public DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x32 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x32 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin
     * @param data variable argument list for custom user spi interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x32_CustomSPI(int8_t rstPin, int8_t dcPin, Args &&... data)
        : DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>(m_spi, rstPin)
        , m_spi(*this, dcPin, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_spi.begin();
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::endController();
        m_spi.end();
    }

private:
    InterfaceSSD1306B<I> m_spi;
};
#ifdef CONFIG_LCDGFX_PLATFORM_I2C
/**
 * Class implements SSD1306B 128x32 lcd display in 1 bit mode over I2C
 */
class DisplaySSD1306B_128x32_I2C: public DisplaySSD1306B_128x32<InterfaceSSD1306B<PlatformI2c>>
{
public:
    /**
     * @brief Inits 128x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform i2c configuration. Please refer to SPlatformI2cConfig.
     */
    explicit DisplaySSD1306B_128x32_I2C(int8_t rstPin, const SPlatformI2cConfig &config = {-1, 0x3C, -1, -1, 0U})
        : DisplaySSD1306B_128x32(m_i2c, rstPin)
        , m_i2c(*this, -1,
                SPlatformI2cConfig{config.busId, static_cast<uint8_t>(config.addr ?: 0x3C), config.scl, config.sda,
                                   config.frequency ?: 400000U})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformI2c> m_i2c;
};
#endif

/**
 * Template class implements SSD1306B 128x32 lcd display in 1 bit mode over custom I2C implementation
 * (user-defined i2c implementation). I - user custom i2c class
 */
template <typename I> class DisplaySSD1306B_128x32_CustomI2C: public DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x32 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param data variable argument list for custom user i2c interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x32_CustomI2C(int8_t rstPin, Args &&... data)
        : DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>(m_i2c, rstPin)
        , m_i2c(*this, -1, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_i2c.begin();
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::endController();
        m_i2c.end();
    }

private:
    InterfaceSSD1306B<I> m_i2c;
};
/**
 * Template class implements SSD1306B 128x32 lcd display in 1 bit mode over custom interface implementation
 * (user-defined interface implementation). I - user custom interface class.
 * This class allows to use display over 6800 and 8080 parallel interfaces
 */
template <typename I> class DisplaySSD1306B_128x32_Custom: public DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x32 lcd display over custom interface (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x32 lcd display over custom interface (based on SSD1306B controller): 1-bit mode
     * User-defined interface `I` will receive frequency (uint32_t) as first argument, and user additional args,
     * specified as data variable argument list.
     *
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin (-1 if not used)
     * @param frequency frequency in HZ, or 0 if to use default display frequency
     * @param data variable argument list for custom user interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x32_Custom(int8_t rstPin, int8_t dcPin, uint32_t frequency, Args &&... data)
        : DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>(m_custom, rstPin)
        , m_custom(*this, dcPin, frequency = frequency ? frequency : 3000000, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_custom.begin();
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x32<InterfaceSSD1306B<I>>::endController();
        m_custom.end();
    }

private:
    InterfaceSSD1306B<I> m_custom;
};
/**
 * Class implements basic functions for 1-bit mode of SSD1306B-based displays
 */
template <typename I> class DisplaySSD1306B_128x64: public DisplaySSD1306B<I>
{
public:
    /**
     * Creates instance of SSD1306B 128x64 controller class for 1-bit mode
     *
     * @param intf interface to use
     * @param rstPin pin to use as HW reset pin for LCD display
     */
    DisplaySSD1306B_128x64(I &intf, int8_t rstPin)
        : DisplaySSD1306B<I>(intf, rstPin)
    {
    }

protected:
    /**
     * Basic SSD1306B 128x64 initialization
     */
    void beginController();

    /**
     * Basic SSD1306B deinitialization
     */
    void endController();
};
#ifdef CONFIG_LCDGFX_PLATFORM_SPI
/**
 * Class implements SSD1306B 128x64 lcd display in 1 bit mode over SPI
 */
class DisplaySSD1306B_128x64_SPI: public DisplaySSD1306B_128x64<InterfaceSSD1306B<PlatformSpi>>
{
public:
    /**
     * @brief Inits 128x64 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x64 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform spi configuration. Please refer to SPlatformSpiConfig.
     */
    explicit DisplaySSD1306B_128x64_SPI(int8_t rstPin, const SPlatformSpiConfig &config = {-1, {-1}, -1, 0U, -1, -1})
        : DisplaySSD1306B_128x64(m_spi, rstPin)
        , m_spi(*this, config.dc,
                SPlatformSpiConfig{
                    config.busId, {config.cs}, config.dc, config.frequency ?: static_cast<uint32_t>(10000000), config.scl, config.sda})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformSpi> m_spi;
};
#endif

/**
 * Template class implements SSD1306B 128x64 lcd display in 1 bit mode over custom SPI implementation
 * (user-defined spi implementation). I - user custom spi class
 */
template <typename I> class DisplaySSD1306B_128x64_CustomSPI: public DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x64 lcd display over spi (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x64 lcd display over spi (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin
     * @param data variable argument list for custom user spi interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x64_CustomSPI(int8_t rstPin, int8_t dcPin, Args &&... data)
        : DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>(m_spi, rstPin)
        , m_spi(*this, dcPin, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_spi.begin();
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::endController();
        m_spi.end();
    }

private:
    InterfaceSSD1306B<I> m_spi;
};
#ifdef CONFIG_LCDGFX_PLATFORM_I2C
/**
 * Class implements SSD1306B 128x64 lcd display in 1 bit mode over I2C
 */
class DisplaySSD1306B_128x64_I2C: public DisplaySSD1306B_128x64<InterfaceSSD1306B<PlatformI2c>>
{
public:
    /**
     * @brief Inits 128x64 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x64 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param config platform i2c configuration. Please refer to SPlatformI2cConfig.
     */
    explicit DisplaySSD1306B_128x64_I2C(int8_t rstPin, const SPlatformI2cConfig &config = {-1, 0x3C, -1, -1, 0U})
        : DisplaySSD1306B_128x64(m_i2c, rstPin)
        , m_i2c(*this, -1,
                SPlatformI2cConfig{config.busId, static_cast<uint8_t>(config.addr ?: 0x3C), config.scl, config.sda,
                                   config.frequency ?: 400000U})
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override;

    /**
     * Closes connection to display
     */
    void end() override;

private:
    InterfaceSSD1306B<PlatformI2c> m_i2c;
};
#endif

/**
 * Template class implements SSD1306B 128x64 lcd display in 1 bit mode over custom I2C implementation
 * (user-defined i2c implementation). I - user custom i2c class
 */
template <typename I> class DisplaySSD1306B_128x64_CustomI2C: public DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x64 lcd display over i2c (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x64 lcd display over i2c (based on SSD1306B controller): 1-bit mode
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param data variable argument list for custom user i2c interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x64_CustomI2C(int8_t rstPin, Args &&... data)
        : DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>(m_i2c, rstPin)
        , m_i2c(*this, -1, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_i2c.begin();
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::endController();
        m_i2c.end();
    }

private:
    InterfaceSSD1306B<I> m_i2c;
};
/**
 * Template class implements SSD1306B 128x64 lcd display in 1 bit mode over custom interface implementation
 * (user-defined interface implementation). I - user custom interface class.
 * This class allows to use display over 6800 and 8080 parallel interfaces
 */
template <typename I> class DisplaySSD1306B_128x64_Custom: public DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>
{
public:
    /**
     * @brief Inits 128x64 lcd display over custom interface (based on SSD1306B controller): 1-bit mode.
     *
     * Inits 128x64 lcd display over custom interface (based on SSD1306B controller): 1-bit mode
     * User-defined interface `I` will receive frequency (uint32_t) as first argument, and user additional args,
     * specified as data variable argument list.
     *
     * @param rstPin pin controlling LCD reset (-1 if not used)
     * @param dcPin pin to use as data/command control pin (-1 if not used)
     * @param frequency frequency in HZ, or 0 if to use default display frequency
     * @param data variable argument list for custom user interface.
     */
    template <typename... Args>
    DisplaySSD1306B_128x64_Custom(int8_t rstPin, int8_t dcPin, uint32_t frequency, Args &&... data)
        : DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>(m_custom, rstPin)
        , m_custom(*this, dcPin, frequency = frequency ? frequency : 3000000, data...)
    {
    }

    /**
     * Initializes SSD1306B lcd in 1-bit mode
     */
    void begin() override
    {
        m_custom.begin();
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::beginController();
    }

    /**
     * Closes connection to display
     */
    void end() override
    {
        DisplaySSD1306B_128x64<InterfaceSSD1306B<I>>::endController();
        m_custom.end();
    }

private:
    InterfaceSSD1306B<I> m_custom;
};
#include "lcd_ssd1306b.inl"

/**
 * @}
 */
