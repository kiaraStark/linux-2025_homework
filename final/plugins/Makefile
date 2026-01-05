CXX = g++
CXXFLAGS = -std=c++11 -Wall
PLUGIN_FLAGS = -fPIC -shared
INCLUDES = -I../include -I../include/device -I../include/plugin

# 设备类源文件
DEVICE_SOURCES = ../src/device/Device.cpp

# 编译windPredictor插件
windPredictor.so: ../src/plugin/LibWindPredictor.cpp
	$(CXX) $(CXXFLAGS) $(PLUGIN_FLAGS) -o $@ $< $(DEVICE_SOURCES) $(INCLUDES)

# 编译anomalyDetector插件
anomalyDetector.so: ../src/plugin/LibAnomalyDetector.cpp
	$(CXX) $(CXXFLAGS) $(PLUGIN_FLAGS) -o $@ $< $(DEVICE_SOURCES) $(INCLUDES)

# 编译testPlugin程序
test: ../src/device/TemperatureDevice.cpp ../src/device/HumidityDevice.cpp ../src/device/PressureDevice.cpp ../src/plugin/PluginManager.cpp
	$(CXX) $(CXXFLAGS) -o testPlugin testPlugin.cpp \
	../src/device/Device.cpp \
	../src/device/TemperatureDevice.cpp \
	../src/device/HumidityDevice.cpp \
	../src/device/PressureDevice.cpp \
	../src/plugin/PluginManager.cpp \
	$(INCLUDES) -ldl

.PHONY: clean

clean:
	rm -f testPlugin *.so