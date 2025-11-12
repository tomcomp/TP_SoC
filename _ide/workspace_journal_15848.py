# 2025-11-04T19:50:42.453027600
import vitis

client = vitis.create_client()
client.set_workspace(path="TP_ublaze_3IS")

comp = client.get_component(name="hello_world")
comp.build()

comp.build()

comp = client.create_app_component(name="animer_hello",platform = "$COMPONENT_LOCATION/../my_platform/export/my_platform/my_platform.xpfm",domain = "standalone_microblaze_0")

vitis.dispose()

