void add_box(Scene* scene, Vec3 min, Vec3 max, Material mat) {
    Vec3 v[8] = {
        vec3_create(min.x, min.y, min.z),
        vec3_create(max.x, min.y, min.z),
        vec3_create(max.x, max.y, min.z),
        vec3_create(min.x, max.y, min.z),
        vec3_create(min.x, min.y, max.z),
        vec3_create(max.x, min.y, max.z),
        vec3_create(max.x, max.y, max.z),
        vec3_create(min.x, max.y, max.z),
    };

    int faces[12][3] = {
        {0,1,2},{0,2,3}, // front
        {5,4,7},{5,7,6}, // back
        {4,0,3},{4,3,7}, // left
        {1,5,6},{1,6,2}, // right
        {3,2,6},{3,6,7}, // top
        {4,5,1},{4,1,0}  // bottom
    };

    for (int i = 0; i < 12; i++)
        scene_add_triangle(scene, v[faces[i][0]], v[faces[i][1]], v[faces[i][2]], mat);
}

// Statue Single Light Sphere
Scene* create_scene_01(void) {
    Scene* scene = scene_create();

    // Materials
    Material stone = material_lambertian(vec3_create(0.65f, 0.65f, 0.7f));
    Material dark  = material_lambertian(vec3_create(0.35f, 0.35f, 0.4f));
    Material light = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.95f, 0.9f), 18.0f)
    );

    // =====================
    // Ground
    // =====================
    add_box(scene,
        vec3_create(-15, -0.5f, -15),
        vec3_create(15, 0, 15),
        dark
    );

    // =====================
    // Base
    // =====================
    add_box(scene,
        vec3_create(-2.2f, 0, -2.2f),
        vec3_create(2.2f, 0.6f, 2.2f),
        stone
    );

    // =====================
    // Legs (taller)
    // =====================
    add_box(scene,
        vec3_create(-1.0f, 0.6f, -0.7f),
        vec3_create(-0.2f, 2.4f, 0.7f),
        stone
    );
    add_box(scene,
        vec3_create(0.2f, 0.6f, -0.7f),
        vec3_create(1.0f, 2.4f, 0.7f),
        stone
    );

    // =====================
    // Torso (taller)
    // =====================
    add_box(scene,
        vec3_create(-1.4f, 2.4f, -0.8f),
        vec3_create(1.4f, 4.6f, 0.8f),
        stone
    );

    // Chest plate
    add_box(scene,
        vec3_create(-1.1f, 3.0f, 0.8f),
        vec3_create(1.1f, 4.2f, 1.2f),
        dark
    );

    // =====================
    // Arms
    // =====================
    add_box(scene,
        vec3_create(-2.3f, 2.6f, -0.7f),
        vec3_create(-1.4f, 4.2f, 0.7f),
        stone
    );
    add_box(scene,
        vec3_create(1.4f, 2.6f, -0.7f),
        vec3_create(2.3f, 4.2f, 0.7f),
        stone
    );

    // =====================
    // Head
    // =====================
    add_box(scene,
        vec3_create(-0.9f, 4.6f, -0.7f),
        vec3_create(0.9f, 6.2f, 0.7f),
        stone
    );

    // Nose
    add_box(scene,
        vec3_create(-0.18f, 5.1f, 0.7f),
        vec3_create(0.18f, 5.7f, 1.0f),
        dark
    );

    // =====================
    // SINGLE LIGHT SOURCE (SPHERE)
    // =====================
    scene_add_sphere(
        scene,
        vec3_create(0.0f, 9.0f, -6.0f), // depan & atas kamera
        1.2f,
        light
    );

    // Ambient kecil tapi cukup
    scene->ambient_light = vec3_create(0.18f, 0.18f, 0.22f);

    return scene;
}

// Ancient Mask Totem
Scene* create_scene_02(void) {
    Scene* scene = scene_create();

    // ===== Materials (natural & relevant colors)
    Material sandstone = material_lambertian(vec3_create(0.78f, 0.7f, 0.55f));
    Material darkstone = material_lambertian(vec3_create(0.35f, 0.33f, 0.3f));
    Material red_clay  = material_lambertian(vec3_create(0.65f, 0.25f, 0.2f));
    Material moss      = material_lambertian(vec3_create(0.25f, 0.45f, 0.25f));
    Material ground    = material_lambertian(vec3_create(0.2f, 0.2f, 0.25f));

    Material sun = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.95f, 0.85f), 20.0f)
    );

    // ===== Ground
    add_box(scene,
        vec3_create(-20, -0.6f, -20),
        vec3_create(20, 0, 20),
        ground
    );

    // ===== Totem base
    add_box(scene,
        vec3_create(-2.5f, 0, -1.5f),
        vec3_create(2.5f, 0.8f, 1.5f),
        darkstone
    );

    // ===== Main head block
    add_box(scene,
        vec3_create(-2.0f, 0.8f, -1.2f),
        vec3_create(2.0f, 4.8f, 1.2f),
        sandstone
    );

    // ===== Eyes
    add_box(scene,
        vec3_create(-1.4f, 3.4f, 1.2f),
        vec3_create(-0.4f, 4.0f, 1.6f),
        darkstone
    );
    add_box(scene,
        vec3_create(0.4f, 3.4f, 1.2f),
        vec3_create(1.4f, 4.0f, 1.6f),
        darkstone
    );

    // ===== Nose (long ritual style)
    add_box(scene,
        vec3_create(-0.4f, 2.4f, 1.2f),
        vec3_create(0.4f, 3.6f, 2.0f),
        red_clay
    );

    // ===== Mouth
    add_box(scene,
        vec3_create(-1.2f, 1.6f, 1.2f),
        vec3_create(1.2f, 2.1f, 1.6f),
        darkstone
    );

    // ===== Cheek ornaments
    add_box(scene,
        vec3_create(-2.3f, 2.2f, -0.6f),
        vec3_create(-1.9f, 3.2f, 0.6f),
        red_clay
    );
    add_box(scene,
        vec3_create(1.9f, 2.2f, -0.6f),
        vec3_create(2.3f, 3.2f, 0.6f),
        red_clay
    );

    // ===== Moss growth (organic accent)
    add_box(scene,
        vec3_create(-2.0f, 0.8f, -1.3f),
        vec3_create(-1.5f, 2.8f, -0.9f),
        moss
    );
    add_box(scene,
        vec3_create(1.5f, 1.0f, -1.3f),
        vec3_create(2.0f, 3.5f, -0.9f),
        moss
    );

    // ===== Crown slab
    add_box(scene,
        vec3_create(-2.2f, 4.8f, -1.4f),
        vec3_create(2.2f, 5.6f, 1.4f),
        darkstone
    );

    // ===== Single Light Source (Sun / Torch)
    scene_add_sphere(
        scene,
        vec3_create(0, 9.5f, -6.0f),
        1.4f,
        sun
    );

    // ===== Ambient (soft, not dark)
    scene->ambient_light = vec3_create(0.22f, 0.22f, 0.25f);

    return scene;
}

// Ancient Ruin Temple
Scene* create_scene_03(void) {
    Scene* scene = scene_create();

    // ===== Materials (ancient & weathered)
    Material stone_main = material_lambertian(vec3_create(0.72f, 0.66f, 0.55f));
    Material stone_dark = material_lambertian(vec3_create(0.35f, 0.33f, 0.32f));
    Material moss       = material_lambertian(vec3_create(0.28f, 0.42f, 0.28f));
    Material dirt       = material_lambertian(vec3_create(0.25f, 0.23f, 0.22f));
    Material altar_red  = material_lambertian(vec3_create(0.55f, 0.25f, 0.22f));

    Material sun = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.95f, 0.85f), 25.0f)
    );

    // =========================
    // Ground / Terrain
    // =========================
    add_box(scene,
        vec3_create(-30, -1.2f, -30),
        vec3_create(30, 0, 30),
        dirt
    );

    // =========================
    // Temple Floor
    // =========================
    add_box(scene,
        vec3_create(-12, 0, -12),
        vec3_create(12, 0.3f, 12),
        stone_dark
    );

    // =========================
    // Back Wall (broken)
    // =========================
    add_box(scene,
        vec3_create(-10, 0.3f, 11.5f),
        vec3_create(10, 4.5f, 12.3f),
        stone_main
    );

    // Broken top chunk
    add_box(scene,
        vec3_create(-6, 4.5f, 11.5f),
        vec3_create(-2, 6.0f, 12.3f),
        stone_main
    );

    // =========================
    // Pillars (some broken)
    // =========================
    float px[4] = { -8, -3, 3, 8 };
    for (int i = 0; i < 4; i++) {
        float h = (i % 2 == 0) ? 5.5f : 3.2f; // broken variation
        add_box(scene,
            vec3_create(px[i] - 0.8f, 0.3f, -8),
            vec3_create(px[i] + 0.8f, h, -6.4f),
            stone_main
        );
    }

    // =========================
    // Side Walls (ruined)
    // =========================
    add_box(scene,
        vec3_create(-12, 0.3f, -12),
        vec3_create(-11.2f, 3.8f, 12),
        stone_main
    );
    add_box(scene,
        vec3_create(11.2f, 0.3f, -12),
        vec3_create(12, 3.0f, 12),
        stone_main
    );

    // Missing chunks (gaps simulated by absence)

    // =========================
    // Central Altar
    // =========================
    add_box(scene,
        vec3_create(-2.2f, 0.3f, -2.2f),
        vec3_create(2.2f, 1.2f, 2.2f),
        altar_red
    );
    add_box(scene,
        vec3_create(-1.5f, 1.2f, -1.5f),
        vec3_create(1.5f, 2.0f, 1.5f),
        stone_dark
    );

    // =========================
    // Fallen Pillar (di lantai)
    // =========================
    add_box(scene,
        vec3_create(-6, 0.3f, 2),
        vec3_create(-1, 1.0f, 3.5f),
        stone_main
    );

    // =========================
    // Moss growth (natural accents)
    // =========================
    add_box(scene,
        vec3_create(-12, 0.3f, -6),
        vec3_create(-11.2f, 2.0f, -2),
        moss
    );
    add_box(scene,
        vec3_create(11.2f, 0.3f, 4),
        vec3_create(12, 1.8f, 9),
        moss
    );
    add_box(scene,
        vec3_create(-2, 0.3f, 10.8f),
        vec3_create(2, 1.8f, 11.5f),
        moss
    );

    // =========================
    // Single Sun Light (realistic)
    // =========================
    scene_add_sphere(
        scene,
        vec3_create(0, 18.0f, -12.0f), // seperti matahari rendah
        2.5f,
        sun
    );

    // =========================
    // Ambient (ancient daylight)
    // =========================
    scene->ambient_light = vec3_create(0.28f, 0.26f, 0.24f);

    return scene;
}

void add_slab(Scene* s, float x, float y, float z, float sx, float sy, float sz, Material m) {
    add_box(s,
        vec3_create(x - sx, y, z - sz),
        vec3_create(x + sx, y + sy, z + sz),
        m
    );
}

// Ancient Ruin Temple - High Detail
Scene* create_scene_04(void) {
    Scene* scene = scene_create();

    // ===== Materials
    Material stone_main = material_lambertian(vec3_create(0.72f, 0.66f, 0.55f));
    Material stone_dark = material_lambertian(vec3_create(0.35f, 0.33f, 0.32f));
    Material stone_mid  = material_lambertian(vec3_create(0.55f, 0.5f, 0.45f));
    Material moss       = material_lambertian(vec3_create(0.3f, 0.45f, 0.3f));
    Material dirt       = material_lambertian(vec3_create(0.23f, 0.22f, 0.21f));

    Material sun = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.95f, 0.85f), 26.0f)
    );

    // =====================
    // Terrain
    // =====================
    add_box(scene,
        vec3_create(-35, -1.5f, -35),
        vec3_create(35, 0, 35),
        dirt
    );

    // =====================
    // TILED FLOOR (many slabs)
    // =====================
    for (int x = -6; x <= 6; x++) {
        for (int z = -6; z <= 6; z++) {
            float h = ((x + z) % 3 == 0) ? 0.22f : 0.18f;
            Material m = ((x + z) % 2 == 0) ? stone_mid : stone_dark;
            add_slab(scene, x * 2.0f, 0, z * 2.0f, 0.95f, h, 0.95f, m);
        }
    }

    // =====================
    // BACK WALL (segmented)
    // =====================
    for (int i = -5; i <= 5; i++) {
        float height = (i % 2 == 0) ? 4.5f : 3.2f;
        add_box(scene,
            vec3_create(i * 2.0f - 0.9f, 0.25f, 11.5f),
            vec3_create(i * 2.0f + 0.9f, height, 12.3f),
            stone_main
        );
    }

    // Wall trim (horizontal detail)
    add_box(scene,
        vec3_create(-11, 3.2f, 11.4f),
        vec3_create(11, 3.6f, 12.5f),
        stone_dark
    );

    // =====================
    // PILLARS (layered)
    // =====================
    float px[4] = {-8, -3, 3, 8};
    for (int i = 0; i < 4; i++) {
        float base = 0.25f;
        float top  = (i % 2 == 0) ? 5.5f : 4.0f;

        // base
        add_box(scene,
            vec3_create(px[i] - 1.0f, base, -7.8f),
            vec3_create(px[i] + 1.0f, base + 0.6f, -6.2f),
            stone_dark
        );

        // shaft
        add_box(scene,
            vec3_create(px[i] - 0.6f, base + 0.6f, -7.4f),
            vec3_create(px[i] + 0.6f, top - 0.6f, -6.6f),
            stone_main
        );

        // capital
        add_box(scene,
            vec3_create(px[i] - 0.9f, top - 0.6f, -7.8f),
            vec3_create(px[i] + 0.9f, top, -6.2f),
            stone_mid
        );
    }

    // =====================
    // CENTRAL ALTAR (multi-step)
    // =====================
    add_box(scene,
        vec3_create(-3.0f, 0.25f, -3.0f),
        vec3_create(3.0f, 0.9f, 3.0f),
        stone_dark
    );
    add_box(scene,
        vec3_create(-2.2f, 0.9f, -2.2f),
        vec3_create(2.2f, 1.6f, 2.2f),
        stone_mid
    );
    add_box(scene,
        vec3_create(-1.4f, 1.6f, -1.4f),
        vec3_create(1.4f, 2.4f, 1.4f),
        stone_main
    );

    // =====================
    // FALLEN BLOCKS (debris)
    // =====================
    add_box(scene,
        vec3_create(-5, 0.25f, 4),
        vec3_create(-2.5f, 1.0f, 5.5f),
        stone_main
    );
    add_box(scene,
        vec3_create(4, 0.25f, 1),
        vec3_create(6, 0.8f, 2.5f),
        stone_mid
    );

    // =====================
    // MOSS PATCHES
    // =====================
    add_box(scene,
        vec3_create(-11, 0.25f, -4),
        vec3_create(-10.3f, 2.5f, -1),
        moss
    );
    add_box(scene,
        vec3_create(10.3f, 0.25f, 6),
        vec3_create(11, 1.8f, 10),
        moss
    );

    // =====================
    // SINGLE SUN LIGHT
    // =====================
    scene_add_sphere(
        scene,
        vec3_create(0, 20.0f, -14.0f),
        2.8f,
        sun
    );

    // =====================
    // Ambient (soft daylight)
    // =====================
    scene->ambient_light = vec3_create(0.3f, 0.28f, 0.25f);

    return scene;
}

// Low-Poly Car
Scene* create_scene_05(void) {
    Scene* scene = scene_create();

    // ===== Materials
    Material car_body   = material_lambertian(vec3_create(0.75f, 0.15f, 0.15f)); // red
    Material car_roof   = material_lambertian(vec3_create(0.6f, 0.12f, 0.12f));
    Material glass      = material_lambertian(vec3_create(0.25f, 0.35f, 0.45f));
    Material tire       = material_lambertian(vec3_create(0.08f, 0.08f, 0.08f));
    Material light_lamp = material_emissive(vec3_scale(vec3_create(1.0f, 0.95f, 0.8f), 6.0f));
    Material ground     = material_lambertian(vec3_create(0.2f, 0.2f, 0.22f));

    Material sun = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.95f, 0.9f), 22.0f)
    );

    // ===== Ground
    add_box(scene,
        vec3_create(-20, -0.3f, -20),
        vec3_create(20, 0, 20),
        ground
    );

    // =====================
    // CAR BODY (lower)
    // =====================
    add_box(scene,
        vec3_create(-3.0f, 0.0f, -1.2f),
        vec3_create(3.0f, 1.0f, 1.2f),
        car_body
    );

    // Front hood
    add_box(scene,
        vec3_create(-3.6f, 0.3f, -1.1f),
        vec3_create(-3.0f, 0.9f, 1.1f),
        car_body
    );

    // Rear trunk
    add_box(scene,
        vec3_create(3.0f, 0.3f, -1.1f),
        vec3_create(3.6f, 0.9f, 1.1f),
        car_body
    );

    // =====================
    // ROOF
    // =====================
    add_box(scene,
        vec3_create(-1.5f, 1.0f, -1.0f),
        vec3_create(1.5f, 1.7f, 1.0f),
        car_roof
    );

    // =====================
    // WINDOWS
    // =====================
    add_box(scene,
        vec3_create(-1.4f, 1.05f, -1.05f),
        vec3_create(1.4f, 1.6f, -0.85f),
        glass
    );
    add_box(scene,
        vec3_create(-1.4f, 1.05f, 0.85f),
        vec3_create(1.4f, 1.6f, 1.05f),
        glass
    );

    // =====================
    // TIRES
    // =====================
    float ty0 = 0.0f;
    float ty1 = 0.7f;

    add_box(scene, vec3_create(-2.5f, ty0, -1.4f), vec3_create(-1.7f, ty1, -0.7f), tire);
    add_box(scene, vec3_create(-2.5f, ty0,  0.7f), vec3_create(-1.7f, ty1,  1.4f), tire);
    add_box(scene, vec3_create( 1.7f, ty0, -1.4f), vec3_create( 2.5f, ty1, -0.7f), tire);
    add_box(scene, vec3_create( 1.7f, ty0,  0.7f), vec3_create( 2.5f, ty1,  1.4f), tire);

    // =====================
    // HEADLIGHTS
    // =====================
    add_box(scene,
        vec3_create(-3.7f, 0.5f, -0.6f),
        vec3_create(-3.5f, 0.8f, -0.2f),
        light_lamp
    );
    add_box(scene,
        vec3_create(-3.7f, 0.5f, 0.2f),
        vec3_create(-3.5f, 0.8f, 0.6f),
        light_lamp
    );

    // =====================
    // SINGLE LIGHT SOURCE
    // =====================
    scene_add_sphere(
        scene,
        vec3_create(0, 12.0f, -10.0f),
        2.5f,
        sun
    );

    scene->ambient_light = vec3_create(0.25f, 0.25f, 0.28f);

    Material headlight = material_emissive(
    vec3_scale(vec3_create(1.0f, 0.95f, 0.85f), 40.0f)
    );

    Material taillight = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.15f, 0.15f), 14.0f)
    );

    Material brake_light = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.05f, 0.05f), 6.0f)
    );

    Material turn_signal = material_emissive(
        vec3_scale(vec3_create(1.0f, 0.6f, 0.1f), 3.5f)
    );

    // Headlights
    add_box(scene,
        vec3_create(-3.75f, 0.5f, -0.7f),
        vec3_create(-3.45f, 0.85f, -0.25f),
        headlight
    );
    add_box(scene,
        vec3_create(-3.75f, 0.5f, 0.25f),
        vec3_create(-3.45f, 0.85f, 0.7f),
        headlight
    );

    // Taillights
    add_box(scene,
        vec3_create(3.45f, 0.55f, -0.8f),
        vec3_create(3.7f, 0.85f, -0.3f),
        taillight
    );
    add_box(scene,
        vec3_create(3.45f, 0.55f, 0.3f),
        vec3_create(3.7f, 0.85f, 0.8f),
        taillight
    );

    // Brake lights (inner)
    add_box(scene,
        vec3_create(3.35f, 0.6f, -0.25f),
        vec3_create(3.55f, 0.9f, -0.05f),
        brake_light
    );
    add_box(scene,
        vec3_create(3.35f, 0.6f, 0.05f),
        vec3_create(3.55f, 0.9f, 0.25f),
        brake_light
    );

    // Front turn signals
    add_box(scene,
        vec3_create(-3.6f, 0.45f, -1.15f),
        vec3_create(-3.3f, 0.7f, -0.95f),
        turn_signal
    );
    add_box(scene,
        vec3_create(-3.6f, 0.45f, 0.95f),
        vec3_create(-3.3f, 0.7f, 1.15f),
        turn_signal
    );

    // Rear turn signals
    add_box(scene,
        vec3_create(3.3f, 0.45f, -1.15f),
        vec3_create(3.6f, 0.7f, -0.95f),
        turn_signal
    );
    add_box(scene,
        vec3_create(3.3f, 0.45f, 0.95f),
        vec3_create(3.6f, 0.7f, 1.15f),
        turn_signal
    );

    return scene;
}

// Moonlit Garden
Scene* create_scene_06(void) {
    Scene* scene = scene_create();

    // Materials
    Material ground = material_lambertian(vec3_create(0.15f, 0.25f, 0.15f)); // Dark grass
    Material stone = material_lambertian(vec3_create(0.6f, 0.6f, 0.65f)); // Stone gray
    Material marble = material_metal(vec3_create(0.9f, 0.9f, 0.95f), 0.2f); // Polished marble
    Material glass = material_dielectric(1.5f);
    Material water = material_metal(vec3_create(0.3f, 0.4f, 0.5f), 0.1f); // Reflective water
    Material bronze = material_metal(vec3_create(0.7f, 0.5f, 0.3f), 0.15f);
    Material moon = material_emissive(vec3_scale(vec3_create(1.0f, 0.98f, 0.9f), 25.0f)); // Moonlight

    // Ground plane
    scene_add_sphere(scene, vec3_create(0, -1000, 0), 1000, ground);

    // === CENTRAL FOUNTAIN STRUCTURE ===
    // Fountain base (octagonal platform using triangles)
    float base_height = 0.3f;
    float base_radius = 4.0f;
    int sides = 8;

    for (int i = 0; i < sides; i++) {
        float angle1 = (i * 2.0f * 3.14159f) / sides;
        float angle2 = ((i + 1) * 2.0f * 3.14159f) / sides;

        Vec3 p1 = vec3_create(base_radius * cos(angle1), 0, base_radius * sin(angle1));
        Vec3 p2 = vec3_create(base_radius * cos(angle2), 0, base_radius * sin(angle2));
        Vec3 p3 = vec3_create(base_radius * cos(angle2), base_height, base_radius * sin(angle2));
        Vec3 p4 = vec3_create(base_radius * cos(angle1), base_height, base_radius * sin(angle1));
        Vec3 center_bottom = vec3_create(0, 0, 0);
        Vec3 center_top = vec3_create(0, base_height, 0);

        // Base bottom
        scene_add_triangle(scene, center_bottom, p2, p1, stone);

        // Base top
        scene_add_triangle(scene, center_top, p3, p4, stone);

        // Side walls
        scene_add_triangle(scene, p1, p2, p3, stone);
        scene_add_triangle(scene, p1, p3, p4, stone);
    }

    // Water pool (flat reflective surface)
    float pool_radius = 3.5f;
    for (int i = 0; i < sides; i++) {
        float angle1 = (i * 2.0f * 3.14159f) / sides;
        float angle2 = ((i + 1) * 2.0f * 3.14159f) / sides;

        Vec3 p1 = vec3_create(pool_radius * cos(angle1), base_height + 0.05f, pool_radius * sin(angle1));
        Vec3 p2 = vec3_create(pool_radius * cos(angle2), base_height + 0.05f, pool_radius * sin(angle2));
        Vec3 center = vec3_create(0, base_height + 0.05f, 0);

        scene_add_triangle(scene, center, p2, p1, water);
    }

    // Central fountain pillar (glass sphere)
    scene_add_sphere(scene, vec3_create(0, 1.5f, 0), 0.8f, glass);

    // Bronze statue on top of fountain
    scene_add_sphere(scene, vec3_create(0, 2.8f, 0), 0.5f, bronze);

    // === FOUR PILLARS AROUND FOUNTAIN ===
    float pillar_distance = 7.0f;
    float pillar_height = 5.0f;
    float pillar_width = 0.6f;

    Vec3 pillar_positions[4] = {
        vec3_create(pillar_distance, 0, 0),
        vec3_create(-pillar_distance, 0, 0),
        vec3_create(0, 0, pillar_distance),
        vec3_create(0, 0, -pillar_distance)
    };

    for (int i = 0; i < 4; i++) {
        Vec3 base = pillar_positions[i];

        // Pillar body (4-sided using triangles)
        Vec3 corners[4] = {
            vec3_create(base.x - pillar_width/2, 0, base.z - pillar_width/2),
            vec3_create(base.x + pillar_width/2, 0, base.z - pillar_width/2),
            vec3_create(base.x + pillar_width/2, 0, base.z + pillar_width/2),
            vec3_create(base.x - pillar_width/2, 0, base.z + pillar_width/2)
        };

        Vec3 top_corners[4] = {
            vec3_create(base.x - pillar_width/2, pillar_height, base.z - pillar_width/2),
            vec3_create(base.x + pillar_width/2, pillar_height, base.z - pillar_width/2),
            vec3_create(base.x + pillar_width/2, pillar_height, base.z + pillar_width/2),
            vec3_create(base.x - pillar_width/2, pillar_height, base.z + pillar_width/2)
        };

        // Four sides of pillar
        for (int j = 0; j < 4; j++) {
            int next = (j + 1) % 4;
            scene_add_triangle(scene, corners[j], corners[next], top_corners[next], marble);
            scene_add_triangle(scene, corners[j], top_corners[next], top_corners[j], marble);
        }

        // Pillar top cap
        scene_add_triangle(scene, top_corners[0], top_corners[1], top_corners[2], marble);
        scene_add_triangle(scene, top_corners[0], top_corners[2], top_corners[3], marble);

        // Glowing sphere on top of each pillar
        scene_add_sphere(scene, vec3_create(base.x, pillar_height + 0.5f, base.z), 0.4f, glass);
    }

    // === GEOMETRIC GARDEN BEDS ===
    // Triangle-shaped garden beds
    float bed_distance = 12.0f;

    // Front left triangular bed
    scene_add_triangle(scene,
        vec3_create(-bed_distance, 0.1f, -8),
        vec3_create(-bed_distance + 3, 0.1f, -8),
        vec3_create(-bed_distance + 1.5f, 0.1f, -5),
        material_lambertian(vec3_create(0.2f, 0.35f, 0.2f)));

    // Front right triangular bed
    scene_add_triangle(scene,
        vec3_create(bed_distance, 0.1f, -8),
        vec3_create(bed_distance - 3, 0.1f, -8),
        vec3_create(bed_distance - 1.5f, 0.1f, -5),
        material_lambertian(vec3_create(0.2f, 0.35f, 0.2f)));

    // === DECORATIVE SPHERES IN GARDEN BEDS ===
    // Colorful decorative stones
    scene_add_sphere(scene, vec3_create(-bed_distance + 1, 0.3f, -7), 0.3f,
        material_lambertian(vec3_create(0.8f, 0.3f, 0.3f))); // Red stone
    scene_add_sphere(scene, vec3_create(-bed_distance + 2, 0.25f, -6.5f), 0.25f,
        material_lambertian(vec3_create(0.3f, 0.3f, 0.8f))); // Blue stone

    scene_add_sphere(scene, vec3_create(bed_distance - 1, 0.3f, -7), 0.3f,
        material_lambertian(vec3_create(0.3f, 0.8f, 0.3f))); // Green stone
    scene_add_sphere(scene, vec3_create(bed_distance - 2, 0.25f, -6.5f), 0.25f,
        material_lambertian(vec3_create(0.8f, 0.8f, 0.3f))); // Yellow stone

    // === PATHWAY STONES ===
    // Create stepping stones path leading to fountain
    for (int i = 0; i < 5; i++) {
        float z_pos = -10 + i * 2.0f;
        scene_add_sphere(scene, vec3_create(0, 0.05f, z_pos), 0.6f,
            material_lambertian(vec3_create(0.5f, 0.5f, 0.55f)));
    }

    // === ARCHED GATEWAY (using triangles) ===
    float gate_x = 0;
    float gate_z = -14;
    float gate_width = 4.0f;
    float gate_height = 6.0f;
    float gate_thickness = 0.4f;

    // Left gate post
    Vec3 left_base[4] = {
        vec3_create(gate_x - gate_width/2 - gate_thickness, 0, gate_z - gate_thickness/2),
        vec3_create(gate_x - gate_width/2, 0, gate_z - gate_thickness/2),
        vec3_create(gate_x - gate_width/2, 0, gate_z + gate_thickness/2),
        vec3_create(gate_x - gate_width/2 - gate_thickness, 0, gate_z + gate_thickness/2)
    };

    Vec3 left_top[4] = {
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x - gate_width/2, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x - gate_width/2, gate_height, gate_z + gate_thickness/2),
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height, gate_z + gate_thickness/2)
    };

    // Build left post
    for (int j = 0; j < 4; j++) {
        int next = (j + 1) % 4;
        scene_add_triangle(scene, left_base[j], left_base[next], left_top[next], stone);
        scene_add_triangle(scene, left_base[j], left_top[next], left_top[j], stone);
    }

    // Right gate post (mirror of left)
    Vec3 right_base[4] = {
        vec3_create(gate_x + gate_width/2, 0, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, 0, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, 0, gate_z + gate_thickness/2),
        vec3_create(gate_x + gate_width/2, 0, gate_z + gate_thickness/2)
    };

    Vec3 right_top[4] = {
        vec3_create(gate_x + gate_width/2, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height, gate_z + gate_thickness/2),
        vec3_create(gate_x + gate_width/2, gate_height, gate_z + gate_thickness/2)
    };

    // Build right post
    for (int j = 0; j < 4; j++) {
        int next = (j + 1) % 4;
        scene_add_triangle(scene, right_base[j], right_base[next], right_top[next], stone);
        scene_add_triangle(scene, right_base[j], right_top[next], right_top[j], stone);
    }

    // Arch top (simplified as horizontal beam)
    Vec3 arch_corners[8] = {
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height, gate_z + gate_thickness/2),
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height, gate_z + gate_thickness/2),
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height + gate_thickness, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height + gate_thickness, gate_z - gate_thickness/2),
        vec3_create(gate_x + gate_width/2 + gate_thickness, gate_height + gate_thickness, gate_z + gate_thickness/2),
        vec3_create(gate_x - gate_width/2 - gate_thickness, gate_height + gate_thickness, gate_z + gate_thickness/2)
    };

    // Front face
    scene_add_triangle(scene, arch_corners[0], arch_corners[1], arch_corners[5], stone);
    scene_add_triangle(scene, arch_corners[0], arch_corners[5], arch_corners[4], stone);

    // Back face
    scene_add_triangle(scene, arch_corners[3], arch_corners[7], arch_corners[6], stone);
    scene_add_triangle(scene, arch_corners[3], arch_corners[6], arch_corners[2], stone);

    // Top face
    scene_add_triangle(scene, arch_corners[4], arch_corners[5], arch_corners[6], stone);
    scene_add_triangle(scene, arch_corners[4], arch_corners[6], arch_corners[7], stone);

    // === MOON (Primary Light Source) ===
    // Large emissive sphere acting as moon in the sky
    scene_add_sphere(scene, vec3_create(-15, 25, -10), 4.0f, moon);

    // === AMBIENT MOONLIGHT ===
    // Very dark ambient to create moonlit atmosphere
    scene->ambient_light = vec3_create(0.08f, 0.1f, 0.15f);

    return scene;
}

// Cyberpunk City
Scene* create_scene_07(void) {
    Scene* scene = scene_create();

    // Materials
    Material ground = material_lambertian(vec3_create(0.1f, 0.1f, 0.12f)); // Dark wet asphalt
    Material concrete = material_lambertian(vec3_create(0.2f, 0.2f, 0.25f)); // Building concrete
    Material metal_dark = material_metal(vec3_create(0.15f, 0.15f, 0.2f), 0.4f); // Dark metal
    Material metal_chrome = material_metal(vec3_create(0.8f, 0.85f, 0.9f), 0.05f); // Chrome
    Material hologram = material_metal(vec3_create(0.2f, 0.6f, 0.9f), 0.7f); // Holographic material
    Material water = material_metal(vec3_create(0.3f, 0.4f, 0.5f), 0.1f); // Reflective water

    // Neon light materials
    Material neon_cyan = material_emissive(vec3_scale(vec3_create(0.0f, 1.0f, 1.0f), 12.0f));
    Material neon_magenta = material_emissive(vec3_scale(vec3_create(1.0f, 0.0f, 0.8f), 12.0f));
    Material neon_yellow = material_emissive(vec3_scale(vec3_create(1.0f, 0.9f, 0.0f), 10.0f));
    Material neon_green = material_emissive(vec3_scale(vec3_create(0.0f, 1.0f, 0.3f), 11.0f));
    Material neon_red = material_emissive(vec3_scale(vec3_create(1.0f, 0.1f, 0.2f), 13.0f));
    Material neon_purple = material_emissive(vec3_scale(vec3_create(0.6f, 0.0f, 1.0f), 11.0f));
    Material neon_orange = material_emissive(vec3_scale(vec3_create(1.0f, 0.4f, 0.0f), 10.0f));
    Material neon_white = material_emissive(vec3_scale(vec3_create(1.0f, 1.0f, 1.0f), 15.0f));

    // Ground plane (wet street)
    scene_add_sphere(scene, vec3_create(0, -1000, 0), 1000, ground);

    // === MAIN CENTRAL SKYSCRAPER (Tall tower with neon strips) ===
    float tower_width = 4.0f;
    float tower_depth = 4.0f;
    float tower_height = 25.0f;
    float tower_x = 0;
    float tower_z = 0;

    // Tower base
    scene_add_triangle(scene,
        vec3_create(tower_x - tower_width/2, 0, tower_z - tower_depth/2),
        vec3_create(tower_x + tower_width/2, 0, tower_z - tower_depth/2),
        vec3_create(tower_x + tower_width/2, 2.0f, tower_z - tower_depth/2),
        concrete);
    scene_add_triangle(scene,
        vec3_create(tower_x - tower_width/2, 0, tower_z - tower_depth/2),
        vec3_create(tower_x + tower_width/2, 2.0f, tower_z - tower_depth/2),
        vec3_create(tower_x - tower_width/2, 2.0f, tower_z - tower_depth/2),
        concrete);

    // Tower main body (with floors)
    int num_floors = 20;
    float floor_height = (tower_height - 2.0f) / num_floors;

    for (int floor = 0; floor < num_floors; floor++) {
        float y_bottom = 2.0f + floor * floor_height;
        float y_top = 2.0f + (floor + 1) * floor_height;

        Material floor_mat = (floor % 2 == 0) ? concrete : metal_dark;

        // Front face
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z - tower_depth/2),
            floor_mat);
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z - tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_top, tower_z - tower_depth/2),
            floor_mat);

        // Back face
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z + tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z + tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_bottom, tower_z + tower_depth/2),
            floor_mat);
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z + tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_top, tower_z + tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z + tower_depth/2),
            floor_mat);

        // Left face
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_top, tower_z - tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_top, tower_z + tower_depth/2),
            floor_mat);
        scene_add_triangle(scene,
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_top, tower_z + tower_depth/2),
            vec3_create(tower_x - tower_width/2, y_bottom, tower_z + tower_depth/2),
            floor_mat);

        // Right face
        scene_add_triangle(scene,
            vec3_create(tower_x + tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z + tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z - tower_depth/2),
            floor_mat);
        scene_add_triangle(scene,
            vec3_create(tower_x + tower_width/2, y_bottom, tower_z - tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_bottom, tower_z + tower_depth/2),
            vec3_create(tower_x + tower_width/2, y_top, tower_z + tower_depth/2),
            floor_mat);
    }

    // Vertical neon strips on tower
    float strip_width = 0.15f;
    for (int strip = 0; strip < 4; strip++) {
        float x_offset = tower_x - tower_width/2 + strip * (tower_width / 3);
        Material strip_color = (strip % 2 == 0) ? neon_cyan : neon_magenta;

        scene_add_triangle(scene,
            vec3_create(x_offset, 2.0f, tower_z - tower_depth/2 - 0.05f),
            vec3_create(x_offset + strip_width, 2.0f, tower_z - tower_depth/2 - 0.05f),
            vec3_create(x_offset + strip_width, tower_height, tower_z - tower_depth/2 - 0.05f),
            strip_color);
        scene_add_triangle(scene,
            vec3_create(x_offset, 2.0f, tower_z - tower_depth/2 - 0.05f),
            vec3_create(x_offset + strip_width, tower_height, tower_z - tower_depth/2 - 0.05f),
            vec3_create(x_offset, tower_height, tower_z - tower_depth/2 - 0.05f),
            strip_color);
    }

    // Tower top antenna with red light
    scene_add_sphere(scene, vec3_create(tower_x, tower_height + 1.5f, tower_z), 0.3f, neon_red);

    // === LEFT SIDE BUILDINGS (Shorter buildings cluster) ===
    float left_positions[5][3] = {
        {-8.0f, 12.0f, -3.0f},  // x, height, z
        {-10.0f, 15.0f, 2.0f},
        {-12.0f, 10.0f, -5.0f},
        {-8.0f, 8.0f, 5.0f},
        {-14.0f, 13.0f, 1.0f}
    };

    for (int i = 0; i < 5; i++) {
        float bld_x = left_positions[i][0];
        float bld_height = left_positions[i][1];
        float bld_z = left_positions[i][2];
        float bld_width = 2.5f;

        // Building body
        scene_add_triangle(scene,
            vec3_create(bld_x - bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, bld_height, bld_z - bld_width/2),
            concrete);
        scene_add_triangle(scene,
            vec3_create(bld_x - bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, bld_height, bld_z - bld_width/2),
            vec3_create(bld_x - bld_width/2, bld_height, bld_z - bld_width/2),
            concrete);

        // Rooftop neon sign
        scene_add_sphere(scene, vec3_create(bld_x, bld_height + 0.5f, bld_z), 0.4f,
            (i % 3 == 0) ? neon_yellow : (i % 3 == 1) ? neon_green : neon_purple);
    }

    // === RIGHT SIDE BUILDINGS ===
    float right_positions[5][3] = {
        {8.0f, 14.0f, -2.0f},
        {10.0f, 11.0f, 3.0f},
        {12.0f, 16.0f, -4.0f},
        {8.0f, 9.0f, 6.0f},
        {14.0f, 12.0f, 0.0f}
    };

    for (int i = 0; i < 5; i++) {
        float bld_x = right_positions[i][0];
        float bld_height = right_positions[i][1];
        float bld_z = right_positions[i][2];
        float bld_width = 2.5f;

        // Building body
        scene_add_triangle(scene,
            vec3_create(bld_x - bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, bld_height, bld_z - bld_width/2),
            metal_dark);
        scene_add_triangle(scene,
            vec3_create(bld_x - bld_width/2, 0, bld_z - bld_width/2),
            vec3_create(bld_x + bld_width/2, bld_height, bld_z - bld_width/2),
            vec3_create(bld_x - bld_width/2, bld_height, bld_z - bld_width/2),
            metal_dark);

        // Rooftop neon
        scene_add_sphere(scene, vec3_create(bld_x, bld_height + 0.5f, bld_z), 0.4f,
            (i % 3 == 0) ? neon_cyan : (i % 3 == 1) ? neon_orange : neon_red);
    }

    // === NEON BILLBOARD STRUCTURES ===
    // Large billboard 1 (left side)
    float billboard1_x = -6.0f;
    float billboard1_z = -10.0f;
    float billboard_width = 4.0f;
    float billboard_height = 3.0f;
    float billboard_y = 5.0f;

    scene_add_triangle(scene,
        vec3_create(billboard1_x - billboard_width/2, billboard_y, billboard1_z),
        vec3_create(billboard1_x + billboard_width/2, billboard_y, billboard1_z),
        vec3_create(billboard1_x + billboard_width/2, billboard_y + billboard_height, billboard1_z),
        neon_magenta);
    scene_add_triangle(scene,
        vec3_create(billboard1_x - billboard_width/2, billboard_y, billboard1_z),
        vec3_create(billboard1_x + billboard_width/2, billboard_y + billboard_height, billboard1_z),
        vec3_create(billboard1_x - billboard_width/2, billboard_y + billboard_height, billboard1_z),
        neon_magenta);

    // Large billboard 2 (right side)
    float billboard2_x = 6.0f;
    float billboard2_z = -10.0f;

    scene_add_triangle(scene,
        vec3_create(billboard2_x - billboard_width/2, billboard_y, billboard2_z),
        vec3_create(billboard2_x + billboard_width/2, billboard_y, billboard2_z),
        vec3_create(billboard2_x + billboard_width/2, billboard_y + billboard_height, billboard2_z),
        neon_cyan);
    scene_add_triangle(scene,
        vec3_create(billboard2_x - billboard_width/2, billboard_y, billboard2_z),
        vec3_create(billboard2_x + billboard_width/2, billboard_y + billboard_height, billboard2_z),
        vec3_create(billboard2_x - billboard_width/2, billboard_y + billboard_height, billboard2_z),
        neon_cyan);

    // === HOLOGRAPHIC PROJECTIONS (Floating geometric shapes) ===
    // Hologram 1 - rotating cube representation
    float holo1_x = -4.0f;
    float holo1_y = 8.0f;
    float holo1_z = 3.0f;
    float holo_size = 1.0f;

    // Cube edges (simplified as triangular faces)
    scene_add_triangle(scene,
        vec3_create(holo1_x - holo_size/2, holo1_y - holo_size/2, holo1_z - holo_size/2),
        vec3_create(holo1_x + holo_size/2, holo1_y - holo_size/2, holo1_z - holo_size/2),
        vec3_create(holo1_x + holo_size/2, holo1_y + holo_size/2, holo1_z - holo_size/2),
        hologram);
    scene_add_triangle(scene,
        vec3_create(holo1_x - holo_size/2, holo1_y - holo_size/2, holo1_z - holo_size/2),
        vec3_create(holo1_x + holo_size/2, holo1_y + holo_size/2, holo1_z - holo_size/2),
        vec3_create(holo1_x - holo_size/2, holo1_y + holo_size/2, holo1_z - holo_size/2),
        hologram);

    // Glowing core
    scene_add_sphere(scene, vec3_create(holo1_x, holo1_y, holo1_z), 0.3f, neon_cyan);

    // Hologram 2 - pyramid
    float holo2_x = 4.0f;
    float holo2_y = 10.0f;
    float holo2_z = 4.0f;

    Vec3 pyramid_peak = vec3_create(holo2_x, holo2_y + 1.5f, holo2_z);
    scene_add_triangle(scene,
        vec3_create(holo2_x - 0.8f, holo2_y, holo2_z - 0.8f),
        vec3_create(holo2_x + 0.8f, holo2_y, holo2_z - 0.8f),
        pyramid_peak,
        hologram);
    scene_add_triangle(scene,
        vec3_create(holo2_x + 0.8f, holo2_y, holo2_z - 0.8f),
        vec3_create(holo2_x + 0.8f, holo2_y, holo2_z + 0.8f),
        pyramid_peak,
        hologram);

    scene_add_sphere(scene, pyramid_peak, 0.2f, neon_magenta);

    // === FLYING VEHICLES (Simplified as glowing geometric shapes) ===
    // Vehicle 1 - sleek craft
    float vehicle1_x = -3.0f;
    float vehicle1_y = 12.0f;
    float vehicle1_z = -5.0f;

    scene_add_triangle(scene,
        vec3_create(vehicle1_x - 0.8f, vehicle1_y, vehicle1_z),
        vec3_create(vehicle1_x + 0.8f, vehicle1_y, vehicle1_z),
        vec3_create(vehicle1_x, vehicle1_y + 0.3f, vehicle1_z - 1.0f),
        metal_chrome);

    // Vehicle lights
    scene_add_sphere(scene, vec3_create(vehicle1_x - 0.5f, vehicle1_y, vehicle1_z), 0.15f, neon_red);
    scene_add_sphere(scene, vec3_create(vehicle1_x + 0.5f, vehicle1_y, vehicle1_z), 0.15f, neon_green);

    // Vehicle 2
    float vehicle2_x = 5.0f;
    float vehicle2_y = 15.0f;
    float vehicle2_z = -3.0f;

    scene_add_sphere(scene, vec3_create(vehicle2_x, vehicle2_y, vehicle2_z), 0.6f, metal_chrome);
    scene_add_sphere(scene, vec3_create(vehicle2_x, vehicle2_y - 0.3f, vehicle2_z), 0.2f, neon_cyan);

    // === NEON SIGNS (Vertical strips on buildings) ===
    int num_signs = 20;
    for (int i = 0; i < num_signs; i++) {
        float sign_x = -15.0f + i * 1.5f;
        float sign_z = (i % 2 == 0) ? -12.0f : -11.0f;
        float sign_height = 3.0f + (i % 3);
        float sign_width = 0.3f;

        Material sign_color = (i % 4 == 0) ? neon_cyan :
                             (i % 4 == 1) ? neon_magenta :
                             (i % 4 == 2) ? neon_yellow : neon_green;

        scene_add_triangle(scene,
            vec3_create(sign_x, 0.5f, sign_z),
            vec3_create(sign_x + sign_width, 0.5f, sign_z),
            vec3_create(sign_x + sign_width, sign_height, sign_z),
            sign_color);
        scene_add_triangle(scene,
            vec3_create(sign_x, 0.5f, sign_z),
            vec3_create(sign_x + sign_width, sign_height, sign_z),
            vec3_create(sign_x, sign_height, sign_z),
            sign_color);
    }

    // === STREET LEVEL DETAILS ===
    // Neon street lights
    int num_street_lights = 8;
    for (int i = 0; i < num_street_lights; i++) {
        float light_x = -10.0f + i * 2.5f;
        float light_z = -8.0f;

        // Light pole (thin)
        scene_add_triangle(scene,
            vec3_create(light_x - 0.1f, 0, light_z),
            vec3_create(light_x + 0.1f, 0, light_z),
            vec3_create(light_x + 0.1f, 4.0f, light_z),
            metal_dark);
        scene_add_triangle(scene,
            vec3_create(light_x - 0.1f, 0, light_z),
            vec3_create(light_x + 0.1f, 4.0f, light_z),
            vec3_create(light_x - 0.1f, 4.0f, light_z),
            metal_dark);

        // Glowing light
        scene_add_sphere(scene, vec3_create(light_x, 4.2f, light_z), 0.3f,
            (i % 2 == 0) ? neon_yellow : neon_white);
    }

    // === MARKET STALLS WITH NEON SIGNS ===
    float stall_positions[6][2] = {
        {-12.0f, -15.0f},
        {-8.0f, -15.0f},
        {-4.0f, -15.0f},
        {4.0f, -15.0f},
        {8.0f, -15.0f},
        {12.0f, -15.0f}
    };

    for (int i = 0; i < 6; i++) {
        float stall_x = stall_positions[i][0];
        float stall_z = stall_positions[i][1];
        float stall_size = 1.5f;
        float stall_height = 2.5f;

        // Stall structure
        scene_add_triangle(scene,
            vec3_create(stall_x - stall_size/2, 0, stall_z),
            vec3_create(stall_x + stall_size/2, 0, stall_z),
            vec3_create(stall_x + stall_size/2, stall_height, stall_z),
            concrete);
        scene_add_triangle(scene,
            vec3_create(stall_x - stall_size/2, 0, stall_z),
            vec3_create(stall_x + stall_size/2, stall_height, stall_z),
            vec3_create(stall_x - stall_size/2, stall_height, stall_z),
            concrete);

        // Neon sign above stall
        scene_add_sphere(scene, vec3_create(stall_x, stall_height + 0.4f, stall_z), 0.25f,
            (i % 3 == 0) ? neon_red : (i % 3 == 1) ? neon_cyan : neon_orange);
    }

    // === REFLECTIVE PUDDLES (Water pools on street) ===
    int num_puddles = 8;
    for (int i = 0; i < num_puddles; i++) {
        float puddle_x = -8.0f + i * 2.0f;
        float puddle_z = -6.0f + (i % 2) * 2.0f;
        float puddle_size = 0.8f;

        scene_add_triangle(scene,
            vec3_create(puddle_x - puddle_size/2, 0.01f, puddle_z - puddle_size/2),
            vec3_create(puddle_x + puddle_size/2, 0.01f, puddle_z - puddle_size/2),
            vec3_create(puddle_x + puddle_size/2, 0.01f, puddle_z + puddle_size/2),
            water);
        scene_add_triangle(scene,
            vec3_create(puddle_x - puddle_size/2, 0.01f, puddle_z - puddle_size/2),
            vec3_create(puddle_x + puddle_size/2, 0.01f, puddle_z + puddle_size/2),
            vec3_create(puddle_x - puddle_size/2, 0.01f, puddle_z + puddle_size/2),
            water);
    }

    // === DRONE STATIONS (Floating platforms) ===
    float drone_station_positions[3][3] = {
        {-10.0f, 18.0f, 5.0f},
        {0.0f, 20.0f, 8.0f},
        {10.0f, 19.0f, 6.0f}
    };

    for (int i = 0; i < 3; i++) {
        float station_x = drone_station_positions[i][0];
        float station_y = drone_station_positions[i][1];
        float station_z = drone_station_positions[i][2];
        float platform_size = 2.0f;

        // Platform
        scene_add_triangle(scene,
            vec3_create(station_x - platform_size/2, station_y, station_z - platform_size/2),
            vec3_create(station_x + platform_size/2, station_y, station_z - platform_size/2),
            vec3_create(station_x + platform_size/2, station_y, station_z + platform_size/2),
            metal_dark);
        scene_add_triangle(scene,
            vec3_create(station_x - platform_size/2, station_y, station_z - platform_size/2),
            vec3_create(station_x + platform_size/2, station_y, station_z + platform_size/2),
            vec3_create(station_x - platform_size/2, station_y, station_z + platform_size/2),
            metal_dark);

        // Beacon light
        scene_add_sphere(scene, vec3_create(station_x, station_y + 0.5f, station_z), 0.3f, neon_white);
    }

    // === ATMOSPHERIC LIGHTING ===
    // Multiple light sources for that neon glow
    scene_add_sphere(scene, vec3_create(-15, 25, -5), 3.0f,
        material_emissive(vec3_scale(vec3_create(0.0f, 0.8f, 1.0f), 8.0f))); // Cyan sky glow

    scene_add_sphere(scene, vec3_create(15, 28, -8), 3.5f,
        material_emissive(vec3_scale(vec3_create(1.0f, 0.0f, 0.6f), 9.0f))); // Magenta sky glow

    scene_add_sphere(scene, vec3_create(0, 35, 10), 4.0f,
        material_emissive(vec3_scale(vec3_create(0.6f, 0.4f, 0.8f), 10.0f))); // Purple ambient

    // === AMBIENT LIGHTING ===
    // Dark cyberpunk atmosphere with slight purple/blue tint
    scene->ambient_light = vec3_create(0.05f, 0.08f, 0.15f);

    return scene;
}

// Medieval Castle
Scene* create_scene_08(void) {
    Scene* scene = scene_create();

    // Materials
    Material ground = material_lambertian(vec3_create(0.3f, 0.5f, 0.2f));
    Material stone_dark = material_lambertian(vec3_create(0.35f, 0.35f, 0.4f));
    Material stone_light = material_lambertian(vec3_create(0.55f, 0.55f, 0.6f));
    Material stone_brick = material_lambertian(vec3_create(0.45f, 0.42f, 0.38f));
    Material wood = material_lambertian(vec3_create(0.4f, 0.25f, 0.15f));
    Material metal = material_metal(vec3_create(0.5f, 0.5f, 0.55f), 0.3f);
    Material roof_red = material_lambertian(vec3_create(0.7f, 0.2f, 0.15f));
    Material water = material_metal(vec3_create(0.2f, 0.4f, 0.5f), 0.2f);
    Material flag = material_lambertian(vec3_create(0.8f, 0.1f, 0.1f));
    Material sun = material_emissive(vec3_scale(vec3_create(1.0f, 0.95f, 0.8f), 35.0f));

    scene_add_sphere(scene, vec3_create(0, -1000, 0), 1000, ground);

    // Macro untuk membuat cube dari triangles
    #define CUBE(x,y,z,w,h,d,m) { \
        float x0=x-w/2,x1=x+w/2,y0=y,y1=y+h,z0=z-d/2,z1=z+d/2; \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x1,y0,z0),vec3_create(x1,y1,z0),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x1,y1,z0),vec3_create(x0,y1,z0),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z1),vec3_create(x1,y1,z1),vec3_create(x1,y0,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z1),vec3_create(x0,y1,z1),vec3_create(x1,y1,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x0,y1,z0),vec3_create(x0,y1,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x0,y1,z1),vec3_create(x0,y0,z1),m); \
        scene_add_triangle(scene,vec3_create(x1,y0,z0),vec3_create(x1,y1,z1),vec3_create(x1,y1,z0),m); \
        scene_add_triangle(scene,vec3_create(x1,y0,z0),vec3_create(x1,y0,z1),vec3_create(x1,y1,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y1,z0),vec3_create(x1,y1,z0),vec3_create(x1,y1,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y1,z0),vec3_create(x1,y1,z1),vec3_create(x0,y1,z1),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x1,y0,z1),vec3_create(x1,y0,z0),m); \
        scene_add_triangle(scene,vec3_create(x0,y0,z0),vec3_create(x0,y0,z1),vec3_create(x1,y0,z1),m); \
    }

    // === MAIN KEEP (Central Tower) - Adjusted for camera view ===
    // Posisi kamera: (10, 8, -15) melihat ke (0, 2, 0)
    // Castle perlu digeser ke depan (Z positif) agar terlihat penuh
    float castle_offset_z = 5.0f;

    CUBE(0, 0, castle_offset_z, 6.0f, 2.0f, 6.0f, stone_dark); // Base

    // Stacked cube floors
    for (int i = 0; i < 8; i++) {
        float y = 2.0f + i * 2.5f;
        CUBE(0, y, castle_offset_z, 5.5f, 2.5f, 5.5f, (i%2)?stone_light:stone_brick);
    }

    float keep_top = 22.0f;
    CUBE(0, keep_top, castle_offset_z, 6.0f, 0.5f, 6.0f, stone_dark); // Roof platform

    // Battlements (merlons)
    for (int s = 0; s < 4; s++) {
        for (int i = 0; i < 5; i++) {
            if (i % 2 == 0) {
                float p = -2.5f + i * 1.2f;
                if (s == 0) CUBE(p, keep_top+0.5f, castle_offset_z-3.0f, 0.6f, 1.0f, 0.5f, stone_dark);
                if (s == 1) CUBE(p, keep_top+0.5f, castle_offset_z+3.0f, 0.6f, 1.0f, 0.5f, stone_dark);
                if (s == 2) CUBE(-3.0f, keep_top+0.5f, castle_offset_z+p, 0.5f, 1.0f, 0.6f, stone_dark);
                if (s == 3) CUBE(3.0f, keep_top+0.5f, castle_offset_z+p, 0.5f, 1.0f, 0.6f, stone_dark);
            }
        }
    }

    // Pyramid roof
    float peak = keep_top + 2.5f;
    scene_add_triangle(scene,vec3_create(-3,keep_top+0.5f,castle_offset_z-3),vec3_create(3,keep_top+0.5f,castle_offset_z-3),vec3_create(0,peak,castle_offset_z),roof_red);
    scene_add_triangle(scene,vec3_create(-3,keep_top+0.5f,castle_offset_z+3),vec3_create(0,peak,castle_offset_z),vec3_create(3,keep_top+0.5f,castle_offset_z+3),roof_red);
    scene_add_triangle(scene,vec3_create(-3,keep_top+0.5f,castle_offset_z-3),vec3_create(0,peak,castle_offset_z),vec3_create(-3,keep_top+0.5f,castle_offset_z+3),roof_red);
    scene_add_triangle(scene,vec3_create(3,keep_top+0.5f,castle_offset_z-3),vec3_create(3,keep_top+0.5f,castle_offset_z+3),vec3_create(0,peak,castle_offset_z),roof_red);

    // Flag
    CUBE(0, peak, castle_offset_z, 0.1f, 2.0f, 0.1f, wood);
    scene_add_triangle(scene,vec3_create(0.1f,peak+2,castle_offset_z),vec3_create(0.1f,peak+1.5f,castle_offset_z),vec3_create(1.0f,peak+1.75f,castle_offset_z),flag);

    // === FOUR CORNER TOWERS (Octagonal) ===
    float cd = 12.0f;
    Vec3 tp[4] = {{-cd,0,castle_offset_z-cd},{cd,0,castle_offset_z-cd},{-cd,0,castle_offset_z+cd},{cd,0,castle_offset_z+cd}};

    for (int t = 0; t < 4; t++) {
        Vec3 p = tp[t];
        CUBE(p.x, 0, p.z, 2.5f, 1.5f, 2.5f, stone_dark); // Base

        // Octagonal body
        for (int lv = 0; lv < 6; lv++) {
            float y0 = 1.5f + lv * 2.2f, y1 = y0 + 2.2f;
            Material m = (lv%2)?stone_light:stone_brick;

            for (int i = 0; i < 8; i++) {
                float a1 = i * 3.14159f / 4, a2 = (i+1) * 3.14159f / 4;
                float r = 2.0f;
                Vec3 v1 = vec3_create(p.x+r*cos(a1),y0,p.z+r*sin(a1));
                Vec3 v2 = vec3_create(p.x+r*cos(a2),y0,p.z+r*sin(a2));
                Vec3 v3 = vec3_create(p.x+r*cos(a2),y1,p.z+r*sin(a2));
                Vec3 v4 = vec3_create(p.x+r*cos(a1),y1,p.z+r*sin(a1));
                scene_add_triangle(scene, v1, v2, v3, m);
                scene_add_triangle(scene, v1, v3, v4, m);
            }
        }

        float tt = 14.7f;
        // Top platform
        for (int i = 0; i < 8; i++) {
            float a1 = i * 3.14159f / 4, a2 = (i+1) * 3.14159f / 4, r = 2.0f;
            scene_add_triangle(scene,vec3_create(p.x,tt,p.z),
                vec3_create(p.x+r*cos(a2),tt,p.z+r*sin(a2)),
                vec3_create(p.x+r*cos(a1),tt,p.z+r*sin(a1)),stone_dark);
        }

        // Conical roof
        for (int i = 0; i < 8; i++) {
            float a1 = i * 3.14159f / 4, a2 = (i+1) * 3.14159f / 4, r = 2.0f;
            scene_add_triangle(scene,
                vec3_create(p.x+r*cos(a1),tt,p.z+r*sin(a1)),
                vec3_create(p.x+r*cos(a2),tt,p.z+r*sin(a2)),
                vec3_create(p.x,tt+3,p.z),roof_red);
        }

        // Battlements
        for (int i = 0; i < 8; i += 2) {
            float a = i * 3.14159f / 4;
            CUBE(p.x+2.3f*cos(a), tt, p.z+2.3f*sin(a), 0.4f, 0.8f, 0.4f, stone_dark);
        }

        // Flag
        CUBE(p.x, tt+3, p.z, 0.1f, 1.5f, 0.1f, wood);
        scene_add_triangle(scene,vec3_create(p.x+0.1f,tt+4.5f,p.z),
            vec3_create(p.x+0.1f,tt+4,p.z),vec3_create(p.x+0.8f,tt+4.25f,p.z),flag);
    }

    // === CURTAIN WALLS ===
    float wh = 8.0f, wt = 1.0f;

    // Front wall (with gate opening) - menghadap kamera
    CUBE(-7.5f, 0, castle_offset_z-cd, 9.0f, wh, wt, stone_brick);
    CUBE(7.5f, 0, castle_offset_z-cd, 9.0f, wh, wt, stone_brick);

    // Merlons on front wall
    for (int i = 0; i < 12; i++) {
        if (i % 2 == 0 && (i < 4 || i > 8)) {
            float x = -cd + i * 2.0f;
            CUBE(x, wh, castle_offset_z-cd, 0.8f, 1.2f, wt, stone_dark);
        }
    }

    // Back wall
    CUBE(0, 0, castle_offset_z+cd, cd*2, wh, wt, stone_brick);
    for (int i = 0; i < 16; i += 2) {
        CUBE(-cd+i*1.5f, wh, castle_offset_z+cd, 0.8f, 1.2f, wt, stone_dark);
    }

    // Left wall
    CUBE(-cd, 0, castle_offset_z, wt, wh, cd*2, stone_brick);
    for (int i = 0; i < 16; i += 2) {
        CUBE(-cd, wh, castle_offset_z-cd+i*1.5f, wt, 1.2f, 0.8f, stone_dark);
    }

    // Right wall
    CUBE(cd, 0, castle_offset_z, wt, wh, cd*2, stone_brick);
    for (int i = 0; i < 16; i += 2) {
        CUBE(cd, wh, castle_offset_z-cd+i*1.5f, wt, 1.2f, 0.8f, stone_dark);
    }

    // === GATEHOUSE ===
    CUBE(-4.0f, 0, castle_offset_z-cd-2, 2.5f, 10.0f, 3.0f, stone_dark);
    CUBE(4.0f, 0, castle_offset_z-cd-2, 2.5f, 10.0f, 3.0f, stone_dark);

    // Gatehouse roof
    scene_add_triangle(scene,vec3_create(-5.5f,10,castle_offset_z-cd-3.5f),vec3_create(5.5f,10,castle_offset_z-cd-3.5f),
        vec3_create(5.5f,10,castle_offset_z-cd-0.5f),roof_red);
    scene_add_triangle(scene,vec3_create(-5.5f,10,castle_offset_z-cd-3.5f),vec3_create(5.5f,10,castle_offset_z-cd-0.5f),
        vec3_create(-5.5f,10,castle_offset_z-cd-0.5f),roof_red);

    // Gate
    CUBE(0, 0, castle_offset_z-cd-1, 4.0f, 6.0f, 1.5f, wood);

    // Portcullis bars
    for (int i = 0; i < 8; i++) {
        CUBE(-1.8f+i*0.5f, 0.2f, castle_offset_z-cd-1, 0.1f, 5.5f, 0.1f, metal);
    }

    // === DRAWBRIDGE ===
    CUBE(0, 0.1f, castle_offset_z-cd-4, 6.0f, 0.3f, 6.0f, wood);
    for (int i = 0; i < 8; i++) {
        CUBE(0, 0.15f, castle_offset_z-cd-7+i*0.8f, 5.5f, 0.05f, 0.6f, wood);
    }

    // === MOAT ===
    float mi = cd + 1, mo = mi + 5;
    CUBE(0, 0.05f, castle_offset_z-(mi+mo)/2, cd*2+10, 0.1f, 5, water);
    CUBE(0, 0.05f, castle_offset_z+(mi+mo)/2, cd*2+10, 0.1f, 5, water);
    CUBE(-(mi+mo)/2, 0.05f, castle_offset_z, 5, 0.1f, cd*2, water);
    CUBE((mi+mo)/2, 0.05f, castle_offset_z, 5, 0.1f, cd*2, water);

    // === INNER BUILDINGS ===
    // Barracks
    CUBE(-7, 0, castle_offset_z+3, 4, 3.5f, 8, stone_light);
    scene_add_triangle(scene,vec3_create(-9,3.5f,castle_offset_z-1),vec3_create(-5,3.5f,castle_offset_z-1),vec3_create(-7,5,castle_offset_z-1),roof_red);
    scene_add_triangle(scene,vec3_create(-9,3.5f,castle_offset_z+7),vec3_create(-7,5,castle_offset_z+7),vec3_create(-5,3.5f,castle_offset_z+7),roof_red);
    scene_add_triangle(scene,vec3_create(-9,3.5f,castle_offset_z-1),vec3_create(-7,5,castle_offset_z-1),vec3_create(-7,5,castle_offset_z+7),roof_red);
    scene_add_triangle(scene,vec3_create(-9,3.5f,castle_offset_z-1),vec3_create(-7,5,castle_offset_z+7),vec3_create(-9,3.5f,castle_offset_z+7),roof_red);
    scene_add_triangle(scene,vec3_create(-5,3.5f,castle_offset_z-1),vec3_create(-7,5,castle_offset_z+7),vec3_create(-5,3.5f,castle_offset_z+7),roof_red);
    scene_add_triangle(scene,vec3_create(-5,3.5f,castle_offset_z-1),vec3_create(-7,5,castle_offset_z-1),vec3_create(-7,5,castle_offset_z+7),roof_red);

    // Great Hall
    CUBE(7, 0, castle_offset_z+3, 5, 4.5f, 10, stone_light);
    scene_add_triangle(scene,vec3_create(4.5f,4.5f,castle_offset_z-2),vec3_create(9.5f,4.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z-2),roof_red);
    scene_add_triangle(scene,vec3_create(4.5f,4.5f,castle_offset_z+8),vec3_create(7,6.5f,castle_offset_z+8),vec3_create(9.5f,4.5f,castle_offset_z+8),roof_red);
    scene_add_triangle(scene,vec3_create(4.5f,4.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z+8),roof_red);
    scene_add_triangle(scene,vec3_create(4.5f,4.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z+8),vec3_create(4.5f,4.5f,castle_offset_z+8),roof_red);
    scene_add_triangle(scene,vec3_create(9.5f,4.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z+8),vec3_create(9.5f,4.5f,castle_offset_z+8),roof_red);
    scene_add_triangle(scene,vec3_create(9.5f,4.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z-2),vec3_create(7,6.5f,castle_offset_z+8),roof_red);
    CUBE(7, 6.5f, castle_offset_z+5, 0.8f, 2, 0.8f, stone_dark); // Chimney

    // Chapel
    CUBE(0, 0, castle_offset_z+8, 4, 5, 4, stone_light);
    CUBE(0, 5, castle_offset_z+8, 0.3f, 1.5f, 0.3f, metal); // Cross vertical
    CUBE(0, 5.8f, castle_offset_z+8, 1.0f, 0.3f, 0.3f, metal); // Cross horizontal

    // === WELL ===
    for (int i = 0; i < 12; i++) {
        float a1 = i * 3.14159f / 6, a2 = (i+1) * 3.14159f / 6, r = 0.8f;
        Vec3 v1 = vec3_create(r*cos(a1),0,castle_offset_z-5+r*sin(a1));
        Vec3 v2 = vec3_create(r*cos(a2),0,castle_offset_z-5+r*sin(a2));
        Vec3 v3 = vec3_create(r*cos(a2),1.2f,castle_offset_z-5+r*sin(a2));
        Vec3 v4 = vec3_create(r*cos(a1),1.2f,castle_offset_z-5+r*sin(a1));
        scene_add_triangle(scene, v1, v2, v3, stone_dark);
        scene_add_triangle(scene, v1, v3, v4, stone_dark);
    }
    scene_add_triangle(scene,vec3_create(-1,1.2f,castle_offset_z-5),vec3_create(1,1.2f,castle_offset_z-5),vec3_create(0,2.5f,castle_offset_z-5),wood);
    scene_add_triangle(scene,vec3_create(0,1.2f,castle_offset_z-6),vec3_create(0,2.5f,castle_offset_z-5),vec3_create(0,1.2f,castle_offset_z-4),wood);

    // === WATCH TOWERS ON WALLS (Hexagonal) ===
    float wp[8][2] = {{-6,castle_offset_z-cd},{6,castle_offset_z-cd},{-6,castle_offset_z+cd},{6,castle_offset_z+cd},
                      {-cd,castle_offset_z-6},{-cd,castle_offset_z+6},{cd,castle_offset_z-6},{cd,castle_offset_z+6}};

    for (int w = 0; w < 8; w++) {
        float wx = wp[w][0], wz = wp[w][1];

        for (int i = 0; i < 6; i++) {
            float a1 = i * 3.14159f / 3, a2 = (i+1) * 3.14159f / 3, r = 1.0f;
            Vec3 v1 = vec3_create(wx+r*cos(a1),wh,wz+r*sin(a1));
            Vec3 v2 = vec3_create(wx+r*cos(a2),wh,wz+r*sin(a2));
            Vec3 v3 = vec3_create(wx+r*cos(a2),wh+4,wz+r*sin(a2));
            Vec3 v4 = vec3_create(wx+r*cos(a1),wh+4,wz+r*sin(a1));
            scene_add_triangle(scene, v1, v2, v3, stone_brick);
            scene_add_triangle(scene, v1, v3, v4, stone_brick);
        }

        // Roof
        for (int i = 0; i < 6; i++) {
            float a1 = i * 3.14159f / 3, a2 = (i+1) * 3.14159f / 3, r = 1.0f;
            scene_add_triangle(scene,
                vec3_create(wx+r*cos(a1),wh+4,wz+r*sin(a1)),
                vec3_create(wx+r*cos(a2),wh+4,wz+r*sin(a2)),
                vec3_create(wx,wh+5.5f,wz),roof_red);
        }
    }

    // === ADDITIONAL DETAILS ===
    // Storage sheds
    for (int i = 0; i < 4; i++) {
        float sx = -9 + i * 2.5f, sz = castle_offset_z-2;
        CUBE(sx, 0, sz, 1.5f, 2.0f, 1.5f, wood);
        scene_add_triangle(scene,vec3_create(sx-0.75f,2,sz-0.75f),
            vec3_create(sx+0.75f,2,sz-0.75f),vec3_create(sx,3,sz),wood);
        scene_add_triangle(scene,vec3_create(sx-0.75f,2,sz+0.75f),
            vec3_create(sx,3,sz),vec3_create(sx+0.75f,2,sz+0.75f),wood);
    }

    // Training dummies
    for (int i = 0; i < 3; i++) {
        float dx = 4 + i * 2, dz = castle_offset_z-4;
        CUBE(dx, 0, dz, 0.2f, 1.5f, 0.2f, wood);
        scene_add_sphere(scene, vec3_create(dx, 1.8f, dz), 0.3f, wood);
    }

    // Barrels
    for (int i = 0; i < 6; i++) {
        float bx = -8 + (i%3) * 1.2f, bz = castle_offset_z+7 + (i/3) * 1.2f;
        scene_add_sphere(scene, vec3_create(bx, 0.4f, bz), 0.4f, wood);
    }

    // === SUN (Primary Light Source) ===
    scene_add_sphere(scene, vec3_create(25, 40, 15), 6.0f, sun);

    // === AMBIENT LIGHTING ===
    scene->ambient_light = vec3_create(0.45f, 0.42f, 0.38f);

    return scene;
}
