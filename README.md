# README #

This Repository contains all source code, Toolchains and flash programming tool needed for Smart Karshak hardware.

### What is this repository for? ###

Version 1.05

www.smartkarshak.com  

### prerequisites to compile this project. ###  
> 1 Linux shell  
> 2 Python 2.7 or above  
> 3 eclipse CDT for code development, it is optional any IDE can be used.  
> 4 USBtoSerial port  

first clone the project into appropriate directory using the follwoing commands  
	> *git clone https://smartkarshak@bitbucket.org/smartkarshak/smartkarshakfirmware.git*  

goto directory Firmware using the follwing commands  
	> *cd smartkarshakfirmware*  
	> *cd Firmware*  
	
and use the following commands for appropriate build targets.  

**build:**  
   > *make*  
**erase flash:**  
   > *make erase_flash*  
**program the device:**  
   > *make flash*  
**clean:**  
   *make clean*  
**rebuild:**  
  > *make rebuild*  
**help:**  
  > *make help*  
  
#### The default serial port would be USB2UART located at /dev/ttyUSB0  if not use the appropriate commands to use the relavent port ####

add user to dialout group to use serial port with the following command  
	> *sudo adduser <username> dialout*  

add permissions to all users to use serial port with the following command  
    > *sudo chmod a+rw /dev/ttyUSB0*
 
### Contribution guidelines ###

* Writing tests
* Code review
* Other guidelines

### Who do I talk to? ###

* Repo owner or admin
* Other community or team contact