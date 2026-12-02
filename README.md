# Reproducibility Instructions 

## Dependencies
These dependencies are in line with the official NS-3 documentation found here: https://www.nsnam.org/docs/release/3.49/installation/html/quick-start.html#prerequisites
* Ubuntu 26.04.1 LTS
* tar and bunzip2 (no minimum version)
* g++ (>= v11.1)
* python3 (>= 3.10)
* cmake (>=3.25)
* at least one of make, ninja or Xcode (no minimum version)


## Steps to Reproduce
These steps are in line with the official NS-3 documentation found here: https://www.nsnam.org/docs/release/3.49/tutorial/html/quick-start.html
* Download ns-3.49 from this link: https://www.nsnam.org/releases/ns-3-49/download/
* unzip with ```tar xjf ns-3.49.tar.bz2```
* ```cd ns-3.49/```
* ```./ns3 configure --enable-examples --enable-tests```
* ```./ns3 build``` (this might take upwards up 5 minutes)
* ```./test.py``` (all tests should PASS or be SKIPped, this confirms the simulator is correctly configured)
* ```cd scratch/```
* copy the 'manet.cc' and 'routing-experiment.h' files to the scratch directory (found in Evidence of Development Code)
* ```../ns3 run manet.cc```
* Optionally, you can run ```../ns3 run "manet.cc --PrintHelp``` to see all of the command line arguments
* ```../ns3 run "manet.cc --flowMonitor=true"``` to use FlowMonitor
* ```../ns3 run "manet.cc --protocol=OLSR"``` to change the routing protocol used from the default AODV to OLSR









