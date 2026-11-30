return {
    name = "Скелет",
    health = 65,

    attack = function(player_hp)
        if player_hp > 70 then
            print("Skeleton makes a cautious strike.")
            return 12
        end

        print("Skeleton uses a heavy strike.")
        return 17
    end
}
