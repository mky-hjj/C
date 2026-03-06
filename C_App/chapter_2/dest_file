#!/system/bin/sh

INIT_PATH="/sys/class/thermal"

# 正确执行命令并获取结果
MaxNumThermalZone=$(ls -l "$INIT_PATH" | grep -c "thermal_zone")

echo "Detected thermal zones: $MaxNumThermalZone"

for i in $(seq 0 $(($MaxNumThermalZone - 1)))
do
    echo "Processing thermal_zone$i"
    if [ ! -f "$INIT_PATH/thermal_zone$i/mode" ]; then
        echo "  -> File not found"
    else
        echo "disabled" > "$INIT_PATH/thermal_zone$i/mode"
        echo "  -> Disabled thermal_zone$i"
    fi
done

# 尝试停止 thermal-engine（仅在支持 init 的系统有效）
stop thermal-engine