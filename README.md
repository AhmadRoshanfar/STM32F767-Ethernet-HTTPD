# STM32F746 Ethernet HTTPD Server

A web server implementation for STM32F746 microcontroller featuring HTTP server functionality with SSI (Server Side Includes) and CGI (Common Gateway Interface) capabilities for hardware interaction.

## Features
- HTTP web server implementation
- Server Side Includes (SSI) support
- Common Gateway Interface (CGI) for dynamic content
- Hardware control via web interface
- Custom 404 error handling

## Pin Configuration

### Ethernet Pins

| Signal | Pin |
|--------|-----|
| ETH_REF_CLK | PA1 |
| ETH_MDIO | PA2 |
| ETH_CRS_DV | PA7 |
| ETH_TXD1 | PB13 |
| ETH_MDC | PC1 |
| ETH_RXD0 | PC4 |
| ETH_RXD1 | PC5 |
| ETH_TX_EN | PG11 |
| ETH_TXD0 | PG13 |

### LED Pins

| Signal | Pin |
|--------|-----|
| LED_RED | PB14 |
| LED_BLUE | PB7 |

## Screenshots

### Home Page
![Home Page](images/home.png)  
*Main landing page showing the application interface*

### 404 Error Page
![404 Page](images/404.png)
*Custom 404 error page with user-friendly messaging*
