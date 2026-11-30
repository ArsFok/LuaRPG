return {
    name = "Гоблин",
    health = 45,

    attack = function(player_hp)
        if player_hp < 30 then
            print("Goblin: finishing strike!")
            return 18
        end

        print("Goblin swings a club.")
        return 10
    end
}
