# 2025-11-12T07:42:09.768965700
import vitis

client = vitis.create_client()
client.set_workspace(path="TP_ublaze_3IS")

comp = client.get_component(name="animer_hello")
comp.build()

comp = client.get_component(name="hello_world")
comp.build()

vitis.dispose()

