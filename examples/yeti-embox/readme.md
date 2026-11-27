# EmBox in YetiVM

## How to build EmBox for YetiVM

```shell
# clone EmBox
git clone https://github.com/embox/embox.git
# set up external project
make -C embox ext_conf EXT_PROJECT_PATH=$(pwd)/demos
# apply config
make -C embox confload-ext_project/minimal/yetivm
# build 
make -C embox
```
note: 

## How to run EmBox

```shell
yeti-vm v ./embox/build/base/bin/embox.bin
```