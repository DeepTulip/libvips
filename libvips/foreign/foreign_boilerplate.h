/* Macros to reduce boilerplate in foreign load/save subclass definitions.
 *
 * Each image format loader/saver needs File, Buffer, and Source/Target
 * subclasses that follow an identical pattern. These macros generate
 * the repetitive struct definitions, build functions, class_init, and
 * init functions.
 */

/*

	Copyright (C) 1991-2005 The National Gallery

	This library is free software; you can redistribute it and/or
	modify it under the terms of the GNU Lesser General Public
	License as published by the Free Software Foundation; either
	version 2.1 of the License, or (at your option) any later version.

	This library is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
	Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public
	License along with this library; if not, write to the Free Software
	Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
	02110-1301  USA

 */

#ifndef VIPS_FOREIGN_BOILERPLATE_H
#define VIPS_FOREIGN_BOILERPLATE_H

/* Generate a complete "load from source" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent (e.g. png, webp, jpeg)
 * @is_a_source_func: function to test if source is this format
 */
#define VIPS_FOREIGN_LOAD_SOURCE_BOILERPLATE(Name, name, name_class, \
	is_a_source_func) \
\
	typedef struct _VipsForeignLoad##Name##Source { \
		VipsForeignLoad##Name parent_object; \
		VipsSource *source; \
	} VipsForeignLoad##Name##Source; \
\
	typedef VipsForeignLoad##Name##Class \
		VipsForeignLoad##Name##SourceClass; \
\
	G_DEFINE_TYPE(VipsForeignLoad##Name##Source, \
		vips_foreign_load_##name##_source, \
		vips_foreign_load_##name_class##_get_type()); \
\
	static int \
		vips_foreign_load_##name##_source_build(VipsObject *object) \
	{ \
		VipsForeignLoad##Name *base = \
			(VipsForeignLoad##Name *) object; \
		VipsForeignLoad##Name##Source *source = \
			(VipsForeignLoad##Name##Source *) object; \
\
		if (source->source) { \
			base->source = source->source; \
			g_object_ref(base->source); \
		} \
\
		return VIPS_OBJECT_CLASS( \
			vips_foreign_load_##name##_source_parent_class) \
			->build(object); \
	} \
\
	static void \
		vips_foreign_load_##name##_source_class_init( \
			VipsForeignLoad##Name##SourceClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
		VipsOperationClass *operation_class = \
			VIPS_OPERATION_CLASS(class); \
		VipsForeignLoadClass *load_class = \
			(VipsForeignLoadClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "load_source"; \
		object_class->description = \
			_("load " #name " from source"); \
		object_class->build = \
			vips_foreign_load_##name##_source_build; \
\
		operation_class->flags |= VIPS_OPERATION_NOCACHE; \
\
		load_class->is_a_source = is_a_source_func; \
\
		VIPS_ARG_OBJECT(class, "source", 1, \
			_("Source"), \
			_("Source to load from"), \
			VIPS_ARGUMENT_REQUIRED_INPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignLoad##Name##Source, source), \
			VIPS_TYPE_SOURCE); \
	} \
\
	static void \
		vips_foreign_load_##name##_source_init( \
			VipsForeignLoad##Name##Source *source) \
	{ \
	}

/* Generate a complete "load from file" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent
 * @is_a_source_func: function to test if source is this format
 * @file_suffs: suffix array (e.g. vips__png_suffs)
 */
#define VIPS_FOREIGN_LOAD_FILE_BOILERPLATE(Name, name, name_class, \
	is_a_source_func, file_suffs) \
\
	typedef struct _VipsForeignLoad##Name##File { \
		VipsForeignLoad##Name parent_object; \
		char *filename; \
	} VipsForeignLoad##Name##File; \
\
	typedef VipsForeignLoad##Name##Class \
		VipsForeignLoad##Name##FileClass; \
\
	G_DEFINE_TYPE(VipsForeignLoad##Name##File, \
		vips_foreign_load_##name##_file, \
		vips_foreign_load_##name_class##_get_type()); \
\
	static int \
		vips_foreign_load_##name##_file_build(VipsObject *object) \
	{ \
		VipsForeignLoad##Name *base = \
			(VipsForeignLoad##Name *) object; \
		VipsForeignLoad##Name##File *file = \
			(VipsForeignLoad##Name##File *) object; \
\
		if (file->filename && \
			!(base->source = \
				vips_source_new_from_file(file->filename))) \
			return -1; \
\
		return VIPS_OBJECT_CLASS( \
			vips_foreign_load_##name##_file_parent_class) \
			->build(object); \
	} \
\
	static gboolean \
		vips_foreign_load_##name##_file_is_a(const char *filename) \
	{ \
		VipsSource *source; \
		gboolean result; \
\
		if (!(source = vips_source_new_from_file(filename))) \
			return FALSE; \
		result = is_a_source_func(source); \
		VIPS_UNREF(source); \
\
		return result; \
	} \
\
	static void \
		vips_foreign_load_##name##_file_class_init( \
			VipsForeignLoad##Name##FileClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
		VipsForeignClass *foreign_class = \
			(VipsForeignClass *) class; \
		VipsForeignLoadClass *load_class = \
			(VipsForeignLoadClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "load"; \
		object_class->description = \
			_("load " #name " from file"); \
		object_class->build = \
			vips_foreign_load_##name##_file_build; \
\
		foreign_class->suffs = file_suffs; \
\
		load_class->is_a = \
			vips_foreign_load_##name##_file_is_a; \
\
		VIPS_ARG_STRING(class, "filename", 1, \
			_("Filename"), \
			_("Filename to load from"), \
			VIPS_ARGUMENT_REQUIRED_INPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignLoad##Name##File, filename), \
			NULL); \
	} \
\
	static void \
		vips_foreign_load_##name##_file_init( \
			VipsForeignLoad##Name##File *file) \
	{ \
	}

/* Generate a complete "load from buffer" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent
 * @is_a_source_func: function to test if source is this format
 */
#define VIPS_FOREIGN_LOAD_BUFFER_BOILERPLATE(Name, name, name_class, \
	is_a_source_func) \
\
	typedef struct _VipsForeignLoad##Name##Buffer { \
		VipsForeignLoad##Name parent_object; \
		VipsBlob *blob; \
	} VipsForeignLoad##Name##Buffer; \
\
	typedef VipsForeignLoad##Name##Class \
		VipsForeignLoad##Name##BufferClass; \
\
	G_DEFINE_TYPE(VipsForeignLoad##Name##Buffer, \
		vips_foreign_load_##name##_buffer, \
		vips_foreign_load_##name_class##_get_type()); \
\
	static int \
		vips_foreign_load_##name##_buffer_build(VipsObject *object) \
	{ \
		VipsForeignLoad##Name *base = \
			(VipsForeignLoad##Name *) object; \
		VipsForeignLoad##Name##Buffer *buffer = \
			(VipsForeignLoad##Name##Buffer *) object; \
\
		if (buffer->blob && \
			!(base->source = vips_source_new_from_memory( \
				VIPS_AREA(buffer->blob)->data, \
				VIPS_AREA(buffer->blob)->length))) \
			return -1; \
\
		return VIPS_OBJECT_CLASS( \
			vips_foreign_load_##name##_buffer_parent_class) \
			->build(object); \
	} \
\
	static gboolean \
		vips_foreign_load_##name##_buffer_is_a_buffer( \
			const void *buf, size_t len) \
	{ \
		VipsSource *source; \
		gboolean result; \
\
		if (!(source = vips_source_new_from_memory(buf, len))) \
			return FALSE; \
		result = is_a_source_func(source); \
		VIPS_UNREF(source); \
\
		return result; \
	} \
\
	static void \
		vips_foreign_load_##name##_buffer_class_init( \
			VipsForeignLoad##Name##BufferClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
		VipsForeignLoadClass *load_class = \
			(VipsForeignLoadClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "load_buffer"; \
		object_class->description = \
			_("load " #name " from buffer"); \
		object_class->build = \
			vips_foreign_load_##name##_buffer_build; \
\
		load_class->is_a_buffer = \
			vips_foreign_load_##name##_buffer_is_a_buffer; \
\
		VIPS_ARG_BOXED(class, "buffer", 1, \
			_("Buffer"), \
			_("Buffer to load from"), \
			VIPS_ARGUMENT_REQUIRED_INPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignLoad##Name##Buffer, blob), \
			VIPS_TYPE_BLOB); \
	} \
\
	static void \
		vips_foreign_load_##name##_buffer_init( \
			VipsForeignLoad##Name##Buffer *buffer) \
	{ \
	}

/* Generate a complete "save to target" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent
 */
#define VIPS_FOREIGN_SAVE_TARGET_BOILERPLATE(Name, name, name_class) \
\
	typedef struct _VipsForeignSave##Name##Target { \
		VipsForeignSave##Name parent_object; \
		VipsTarget *target; \
	} VipsForeignSave##Name##Target; \
\
	typedef VipsForeignSave##Name##Class \
		VipsForeignSave##Name##TargetClass; \
\
	G_DEFINE_TYPE(VipsForeignSave##Name##Target, \
		vips_foreign_save_##name##_target, \
		vips_foreign_save_##name_class##_get_type()); \
\
	static int \
		vips_foreign_save_##name##_target_build(VipsObject *object) \
	{ \
		VipsForeignSave##Name *base = \
			(VipsForeignSave##Name *) object; \
		VipsForeignSave##Name##Target *target = \
			(VipsForeignSave##Name##Target *) object; \
\
		if (target->target) { \
			base->target = target->target; \
			g_object_ref(base->target); \
		} \
\
		return VIPS_OBJECT_CLASS( \
			vips_foreign_save_##name##_target_parent_class) \
			->build(object); \
	} \
\
	static void \
		vips_foreign_save_##name##_target_class_init( \
			VipsForeignSave##Name##TargetClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "save_target"; \
		object_class->description = \
			_("save image to target as " #name); \
		object_class->build = \
			vips_foreign_save_##name##_target_build; \
\
		VIPS_ARG_OBJECT(class, "target", 1, \
			_("Target"), \
			_("Target to save to"), \
			VIPS_ARGUMENT_REQUIRED_INPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignSave##Name##Target, target), \
			VIPS_TYPE_TARGET); \
	} \
\
	static void \
		vips_foreign_save_##name##_target_init( \
			VipsForeignSave##Name##Target *target) \
	{ \
	}

/* Generate a complete "save to file" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent
 */
#define VIPS_FOREIGN_SAVE_FILE_BOILERPLATE(Name, name, name_class) \
\
	typedef struct _VipsForeignSave##Name##File { \
		VipsForeignSave##Name parent_object; \
		char *filename; \
	} VipsForeignSave##Name##File; \
\
	typedef VipsForeignSave##Name##Class \
		VipsForeignSave##Name##FileClass; \
\
	G_DEFINE_TYPE(VipsForeignSave##Name##File, \
		vips_foreign_save_##name##_file, \
		vips_foreign_save_##name_class##_get_type()); \
\
	static int \
		vips_foreign_save_##name##_file_build(VipsObject *object) \
	{ \
		VipsForeignSave##Name *base = \
			(VipsForeignSave##Name *) object; \
		VipsForeignSave##Name##File *file = \
			(VipsForeignSave##Name##File *) object; \
\
		if (file->filename && \
			!(base->target = \
				vips_target_new_to_file(file->filename))) \
			return -1; \
\
		return VIPS_OBJECT_CLASS( \
			vips_foreign_save_##name##_file_parent_class) \
			->build(object); \
	} \
\
	static void \
		vips_foreign_save_##name##_file_class_init( \
			VipsForeignSave##Name##FileClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "save"; \
		object_class->description = \
			_("save image to file as " #name); \
		object_class->build = \
			vips_foreign_save_##name##_file_build; \
\
		VIPS_ARG_STRING(class, "filename", 1, \
			_("Filename"), \
			_("Filename to save to"), \
			VIPS_ARGUMENT_REQUIRED_INPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignSave##Name##File, filename), \
			NULL); \
	} \
\
	static void \
		vips_foreign_save_##name##_file_init( \
			VipsForeignSave##Name##File *file) \
	{ \
	}

/* Generate a complete "save to buffer" subclass.
 *
 * @Name: CamelCase format name (e.g. Png, Webp, Jpeg)
 * @name: lowercase format name (e.g. png, webp, jpeg)
 * @name_class: lowercase class prefix for parent
 */
#define VIPS_FOREIGN_SAVE_BUFFER_BOILERPLATE(Name, name, name_class) \
\
	typedef struct _VipsForeignSave##Name##Buffer { \
		VipsForeignSave##Name parent_object; \
		VipsArea *buf; \
	} VipsForeignSave##Name##Buffer; \
\
	typedef VipsForeignSave##Name##Class \
		VipsForeignSave##Name##BufferClass; \
\
	G_DEFINE_TYPE(VipsForeignSave##Name##Buffer, \
		vips_foreign_save_##name##_buffer, \
		vips_foreign_save_##name_class##_get_type()); \
\
	static int \
		vips_foreign_save_##name##_buffer_build(VipsObject *object) \
	{ \
		VipsForeignSave##Name *base = \
			(VipsForeignSave##Name *) object; \
		VipsForeignSave##Name##Buffer *buffer = \
			(VipsForeignSave##Name##Buffer *) object; \
\
		VipsBlob *blob; \
\
		if (!(base->target = vips_target_new_to_memory())) \
			return -1; \
\
		if (VIPS_OBJECT_CLASS( \
			vips_foreign_save_##name##_buffer_parent_class) \
				->build(object)) \
			return -1; \
\
		g_object_get(base->target, "blob", &blob, NULL); \
		g_object_set(buffer, "buffer", blob, NULL); \
		vips_area_unref(VIPS_AREA(blob)); \
\
		return 0; \
	} \
\
	static void \
		vips_foreign_save_##name##_buffer_class_init( \
			VipsForeignSave##Name##BufferClass *class) \
	{ \
		GObjectClass *gobject_class = G_OBJECT_CLASS(class); \
		VipsObjectClass *object_class = \
			(VipsObjectClass *) class; \
\
		gobject_class->set_property = vips_object_set_property; \
		gobject_class->get_property = vips_object_get_property; \
\
		object_class->nickname = #name "save_buffer"; \
		object_class->description = \
			_("save image to buffer as " #name); \
		object_class->build = \
			vips_foreign_save_##name##_buffer_build; \
\
		VIPS_ARG_BOXED(class, "buffer", 1, \
			_("Buffer"), \
			_("Buffer to save to"), \
			VIPS_ARGUMENT_REQUIRED_OUTPUT, \
			G_STRUCT_OFFSET( \
				VipsForeignSave##Name##Buffer, buf), \
			VIPS_TYPE_BLOB); \
	} \
\
	static void \
		vips_foreign_save_##name##_buffer_init( \
			VipsForeignSave##Name##Buffer *buffer) \
	{ \
	}

#endif /*VIPS_FOREIGN_BOILERPLATE_H*/
