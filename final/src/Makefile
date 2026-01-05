client:
	g++ -g -I../include -std=c++11 -o client \
		RunClient.cpp \
		WeatherStation.cpp \
		../src/device/Device.cpp \
		../src/device/HumidityDevice.cpp \
		../src/device/PressureDevice.cpp \
		../src/device/TemperatureDevice.cpp \
		../src/plugin/LibEnumerator.cpp \
		../src/plugin/PluginManager.cpp \
		../src/task/SensorTask.cpp \
		../src/task/StationReport.cpp \
		../src/task/TaskMigrator.cpp \
		-ldl -lpthread

server:
	g++ -g -I../include -std=c++11 -o server \
		RunServer.cpp \
		CentralServer.cpp \
		WeatherStation.cpp \
		../src/device/Device.cpp \
		../src/device/HumidityDevice.cpp \
		../src/device/PressureDevice.cpp \
		../src/device/TemperatureDevice.cpp \
		../src/plugin/LibEnumerator.cpp \
		../src/plugin/PluginManager.cpp \
		../src/task/SensorTask.cpp \
		../src/task/StationReport.cpp \
		../src/task/TaskMigrator.cpp \
		-ldl -lpthread

clean:
	rm -f client server *.o