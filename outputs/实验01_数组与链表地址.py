"""实验 01：观察顺序存储与链式存储如何表示逻辑关系。

运行：
    python 实验01_数组与链表地址.py

观察重点：
1. 数组元素地址之间的差值是否恒定？
2. 链表结点地址是否必须连续？
3. next 字段自身存在哪里？
4. next 字段中保存的值是什么？
"""

import ctypes


class Node(ctypes.Structure):
    pass


NodePointer = ctypes.POINTER(Node)
Node._fields_ = [
    ("data", ctypes.c_int),
    ("next", NodePointer),
]


def hexadecimal(address):
    """把地址统一显示成十六进制。"""
    return "NULL" if address is None else f"0x{address:016X}"


def array_experiment():
    print("一、顺序存储：数组元素的地址")
    values = [10, 20, 30, 40, 50]
    array_type = ctypes.c_int * len(values)
    array = array_type(*values)

    base = ctypes.addressof(array)
    element_size = ctypes.sizeof(ctypes.c_int)

    print(f"数组首地址 base = {hexadecimal(base)}")
    print(f"每个元素大小 L  = {element_size} 字节")
    print()
    print("下标  值    实际地址              公式计算地址          与前项地址差")

    previous_address = None
    for index, value in enumerate(array):
        actual_address = ctypes.addressof(array) + index * element_size
        calculated_address = base + index * element_size
        difference = (
            "-"
            if previous_address is None
            else str(actual_address - previous_address)
        )
        print(
            f"{index:<5} {value:<5} "
            f"{hexadecimal(actual_address):<21} "
            f"{hexadecimal(calculated_address):<21} "
            f"{difference}"
        )
        previous_address = actual_address

    print()
    target_index = 4
    target_address = base + target_index * element_size
    print(
        f"访问 array[{target_index}]：直接计算 "
        f"base + {target_index} × {element_size} = {hexadecimal(target_address)}"
    )
    print("不需要先访问 array[0] 到 array[3]。")


def linked_list_experiment():
    print("\n二、链式存储：结点地址和 next 字段")

    # 插入一些不同大小的无关对象，只是为了更容易观察到分散的结点地址。
    noise = []
    node_pointers = []
    for index, value in enumerate([10, 20, 30, 40, 50]):
        noise.append(ctypes.create_string_buffer(37 + index * 19))
        node_pointers.append(ctypes.pointer(Node(value, NodePointer())))

    for index in range(len(node_pointers) - 1):
        node_pointers[index].contents.next = node_pointers[index + 1]

    head = node_pointers[0]
    print(f"head 中保存的首结点地址 = {hexadecimal(ctypes.addressof(head.contents))}")
    print(f"Node 大小               = {ctypes.sizeof(Node)} 字节")
    print(f"next 字段在结点内的偏移 = {Node.next.offset} 字节")
    print()
    print("序号  data  当前结点地址          next字段自身地址       next保存的目标地址")

    current = head
    index = 0
    while bool(current):
        node_address = ctypes.addressof(current.contents)
        next_field_address = node_address + Node.next.offset
        next_target_address = ctypes.cast(
            current.contents.next, ctypes.c_void_p
        ).value

        print(
            f"{index:<5} {current.contents.data:<5} "
            f"{hexadecimal(node_address):<21} "
            f"{hexadecimal(next_field_address):<21} "
            f"{hexadecimal(next_target_address)}"
        )
        current = current.contents.next
        index += 1

    print()
    print("寻找第 5 个结点时，只有 head 还不够：")
    print("必须读取第 1 个结点的 next，再读取第 2 个结点的 next……")
    print("链表的逻辑相邻由 next 保存的地址表示，而不是由结点地址相邻表示。")

    # 保持实验对象在函数结束前存活。
    _ = noise, node_pointers


def questions():
    print("\n三、运行后请回答")
    print("1. 数组中第 i 个元素的地址为什么可以由公式直接算出？")
    print("2. 链表中相邻结点的地址差是否固定？这会影响逻辑顺序吗？")
    print("3. next 字段自身的地址和 next 保存的目标地址有什么区别？")
    print("4. 若已经直接给出第 5 个结点的指针，还需要从 head 遍历吗？")


if __name__ == "__main__":
    array_experiment()
    linked_list_experiment()
    questions()
