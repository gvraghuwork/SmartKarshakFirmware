# README #
This Repository contains all source code, Toolchains and flash programming tool needed for Smart Karshak hardware.   
### What is this repository for? ###  
- Version 1.05  
- www.smartkarshak.com  
### Prerequisites to compile this project. ###  
 1. Linux shell  
 2. Python 2.7 or above  
 3. eclipse CDT for code development, it is optional any IDE can be used.  
 4. USBtoSerial port  

##### First clone the project into appropriate directory using the follwoing commands #####  
```sh
$ git clone https://smartkarshak@bitbucket.org/smartkarshak/smartkarshakfirmware.git 
```
##### Goto directory Firmware using the follwing commands  
```sh
$ cd smartkarshakfirmware*  
$ cd Firmware*  
```
##### Use the following commands for appropriate build targets. #####  
#
**Build:**
```sh
$ make
```
**Erase Flash:**  
```sh
$ make erase_flash
```
**Program the device:**  
 ```sh
$ make flash
```
**clean:**  
```sh 
$ make clean
```
**rebuild:**  
```sh 
$ make rebuild
```
**help:**  
```sh
$ make help
 ```
#### The default serial port would be USB2UART located at /dev/ttyUSB0  if not use the appropriate commands to use the relavent port ####
**add user to dialout group to use serial port with the following command**
```sh
$ sudo adduser <username> dialout
```
**add permissions to all users to use serial port with the following command**
```sh 
$ sudo chmod a+rw /dev/ttyUSB0
```
 
### Contribution guidelines ###

* Writing tests
* Code review
* Other guidelines

### Who do I talk to? ###

* Repo owner or admin
* Other community or team contact
