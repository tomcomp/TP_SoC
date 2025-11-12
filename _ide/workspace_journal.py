# 2025-11-12T08:01:08.695135300
import vitis

client = vitis.create_client()
client.set_workspace(path="TP_ublaze_3IS")

comp = client.get_component(name="Test_SEG7")
comp.build()

comp.build()

comp.build()

comp.build()

comp = client.get_component(name="hello_world")
comp.build()

comp.build()

comp.build()

comp = client.get_component(name="animer_hello")
comp.build()

comp.build()

comp = client.get_component(name="hello_world")
comp.build()

comp.build()

comp.build()

platform = client.get_component(name="my_platform")
status = platform.build()

comp.build()

comp.build()

comp.build()

comp = client.get_component(name="Test_SEG7")
comp.build()

comp.build()

comp = client.get_component(name="animer_hello")
comp.build()

comp.build()

comp.build()

