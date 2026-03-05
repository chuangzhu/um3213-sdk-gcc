"""
pyOCD User Script for Unicmicro UM321x
"""
import os
from pyocd.core.memory_map import MemoryMap, FlashRegion, RamRegion
from pyocd.coresight.coresight_target import CoreSightTarget
from pyocd.target import TARGET

# 获取当前脚本所在目录，以便定位 FLM 烧录算法文件
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
FLM_PATH = os.path.join(SCRIPT_DIR, "UM321x.FLM")

class UM321x_Target(CoreSightTarget):
    """
    广芯微电子 UM321x 自定义目标类
    """
    VENDOR = "Unicmicro"

    def __init__(self, session):
        # 定义目标芯片的内存映射
        memory_map = MemoryMap(
            FlashRegion(
                name="Flash Block",
                start=0x00000000,         # BaseAddr="0x0"
                length=0x10000,           # MaxSize="0x10000" (64KB)
                flm=FLM_PATH,             # 烧录算法路径
                is_boot_memory=True
            ),
            RamRegion(
                name="WorkRAM",
                start=0x20000000,         # WorkRAMAddr="0x20000000"
                length=0x2000,            # WorkRAMSize="0x2000" (8KB)
                is_default=True
            )
        )
        # 调用正确的父类初始化，并将内存映射传入
        super(UM321x_Target, self).__init__(session, memory_map)

# 将自定义目标注册到 pyOCD 字典中，名称必须全小写
TARGET["um321x"] = UM321x_Target
