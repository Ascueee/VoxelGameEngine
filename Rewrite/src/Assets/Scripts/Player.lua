local entityManager = EntityManager.new()
local inputManager = InputSystem.new()
local modelStorage = ModelStorage.new()
local textureStorage = TextureStorage.new()
local speed = 1;
local isRunning = false
local isRunningBackward = false

function Load(entity)
    print "[Script]Loading the script..."

    --modifies transform package
    entity.transform.position = Vector3.new(850, 250, -10)
    entity.transform.scale = Vector3.new(0.01, 0.01, 0.01)
    --entity.transform.scale = Vector3.new(1.0, 1.0, 1.0)
    entity.transform.rotation = Quaternion.new(1, 0, 0, 0)

    --sets entity model
    entity.modelController.model = modelStorage:GetModel("test")
    entity.modelController.model:GetMesh("Mesh").texture = textureStorage:GetTexture("PlayerSkin")

    entity.animationController.currentAnimation = "testRun"
    entity.animationController.rigName = entity.modelController.model:GetRig()

    --need to set animation rig if entity is animated

end

function Update(entity)
    EntityMovement(entity)
    EntityCamera(entity)
    
    --need to check if isRunning true if so then play running animation

    --entity.transform.rotation = entity.transform.rotation + Quaternion.new(1, 0, 0, 0.1);

    --updates camera position with an offset
    entity.camera.position = entity.transform.position + Vector3.new(0, 0, 10); 
end

function EntityMovement(entity)
    if inputManager:IsKeyPressed(Keys.W) then
        entity.transform.position = entity.transform.position + Vector3.new(0, 0, speed)
        isRunning = true
        isRunningBackward = false
    end

    if inputManager:IsKeyPressed(Keys.S) then
        entity.transform.position = entity.transform.position + Vector3.new(0, 0, -speed)
        isRunningBackward = true
        isRunning = false
    end

    if inputManager:IsKeyPressed(Keys.A) then
        entity.transform.position = entity.transform.position + Vector3.new(-speed, 0, 0)
        isRunning = true
        isRunningBackward = false
    end

    if inputManager:IsKeyPressed(Keys.D) then
        entity.transform.position = entity.transform.position + Vector3.new(speed, 0, 0)
        isRunning = true
        isRunningBackward = false
    end
end

function EntityCamera(entity)
    --print("mouse X: ", inputManager.mouseX)
end