import bpy
import sys

# Clear scene
bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete()

# Import OBJ (NEW API for Blender 4.x)
obj_file = sys.argv[-2]
bpy.ops.wm.obj_import(filepath=obj_file)

# Select imported object
obj = bpy.context.selected_objects[0]
bpy.context.view_layer.objects.active = obj

# Enter edit mode
bpy.ops.object.mode_set(mode='EDIT')
bpy.ops.mesh.select_all(action='SELECT')

# Smart UV Project (best automatic unwrapping)
bpy.ops.uv.smart_project(angle_limit=66, island_margin=0.02)

# Back to object mode
bpy.ops.object.mode_set(mode='OBJECT')

# Export with UVs (NEW API for Blender 4.x)
output_file = sys.argv[-1]
bpy.ops.wm.obj_export(filepath=output_file, export_uv=True)

print(f"UV unwrapped! Saved to {output_file}")