obj-m := ferrite.o

ccflags-y += -I$(src)/include

ferrite-y := src/main.o

# Core
ferrite-y += src/core/controller.o
ferrite-y += src/core/config.o
ferrite-y += src/core/state.o
ferrite-y += src/core/ring.o

# Metrics
ferrite-y += src/metrics/cpu.o
ferrite-y += src/metrics/idle.o
ferrite-y += src/metrics/power.o

# Predictor
ferrite-y += src/predictor/predictor.o
ferrite-y += src/predictor/features.o
ferrite-y += src/predictor/tcn.o
ferrite-y += src/predictor/quant.o

# Policy
ferrite-y += src/policy/policy.o
ferrite-y += src/policy/optimizer.o

# Interface
ferrite-y += src/interface/sysfs.o
ferrite-y += src/interface/debugfs.o